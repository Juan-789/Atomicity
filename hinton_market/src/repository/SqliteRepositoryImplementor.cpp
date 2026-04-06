#include "headers/repository/SqliteRepositoryImplementor.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <algorithm>
#include <QFileInfo>

SqliteRepositoryImplementor::SqliteRepositoryImplementor(const QString& dbPath) {
    if (openDatabase(dbPath)) {
        createTables();
        initializeTables();
    }
}

SqliteRepositoryImplementor::~SqliteRepositoryImplementor() {
    if (db.isOpen()) {
        db.close();
        qDebug() << "DB was opened and now closed:";
    }
}


bool SqliteRepositoryImplementor::openDatabase(const QString& dbPath)
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(dbPath);  

    qDebug() << "Requested DB path:" << dbPath;
    qDebug() << "Absolute DB path:" << QFileInfo(dbPath).absoluteFilePath();

    if (!db.open()) {
        qWarning() << "Failed to open database:" << db.lastError().text();
        return false;
    }

    QSqlQuery pragma(db);
    if (!pragma.exec("PRAGMA foreign_keys = ON;")) {
        qWarning() << "Failed to enable foreign keys:" << pragma.lastError().text();
        return false;
    }

    qDebug() << "Database opened successfully:" << dbPath;
    return true;
}



QString SqliteRepositoryImplementor::categoryToString(VendorCategory cat) const {
    return (cat == VendorCategory::Food) ? "Food" : "Artisan";
}


VendorCategory SqliteRepositoryImplementor::stringToCategory(const QString& str) const {
    return (str == "Food") ? VendorCategory::Food : VendorCategory::Artisan;
}



// ============= IMPLEMENTATION STUBS =============
User* SqliteRepositoryImplementor::findUserByNameOrUsername(const QString& text) const
{
    QSqlQuery query(db);
    query.prepare(R"(
        SELECT u.*, v.business_name, v.mailing_address, v.category
        FROM users u
        LEFT JOIN vendors v ON u.username = v.username
        WHERE LOWER(u.name) = LOWER(?) OR LOWER(u.username) = LOWER(?)
        LIMIT 1;
    )");

    query.addBindValue(text.trimmed());
    query.addBindValue(text.trimmed());

    if (!query.exec()) {
        qWarning() << "findUserByNameOrUsername query failed:" << query.lastError().text();
        return nullptr;
    }

    if (query.next()) {
        return createUserFromQuery(query);
    }

    return nullptr;
}


QList<User*> SqliteRepositoryImplementor::getUsers() const
{
    QList<User*> result;
    QSqlQuery query(db);
    query.prepare(R"(
        SELECT u.*, v.business_name, v.mailing_address, v.category
        FROM users u
        LEFT JOIN vendors v ON u.username = v.username
        ORDER BY u.username;
    )");

    if (query.exec()) {
        while (query.next()) {
            User* user = createUserFromQuery(query);
            if (user) {
                result.append(user);
            }
        }
    } else {
        qWarning() << "getUsers query failed:" << query.lastError().text();
    }

    return result;
}


// === Market Schedule ===

QList<MarketDate*> SqliteRepositoryImplementor::getMarketDates() const
{
    QList<MarketDate*> result;
    QSqlQuery query(db);

    query.prepare(R"(
        SELECT date
        FROM market_dates
        ORDER BY date ASC;
    )");

    if (!query.exec()) {
        qWarning() << "getMarketDates query failed:" << query.lastError().text();
        return result;
    }

    while (query.next()) {
        QString date = query.value("date").toString();
        result.append(new MarketDate(date));
    }

    return result;
}


MarketDate* SqliteRepositoryImplementor::findMarketDate(const QString& date) const
{
    QSqlQuery query(db);

    query.prepare(R"(
        SELECT date
        FROM market_dates
        WHERE date = ?
        LIMIT 1;
    )");

    query.addBindValue(date);

    if (!query.exec()) {
        qWarning() << "findMarketDate query failed:" << query.lastError().text();
        return nullptr;
    }

    if (query.next()) {
        return new MarketDate(query.value("date").toString());
    }

    return nullptr;
}


// === Waitlist ====

bool SqliteRepositoryImplementor::waitlistEntryExists(const QString& vendorUsername,
                                                      const QString& marketDate,
                                                      VendorCategory category) const
{
    QSqlQuery query(db);
    query.prepare(R"(
        SELECT 1 FROM waitlist_entries
        WHERE vendor_username = ? AND market_date = ? AND category = ?
        LIMIT 1;
    )");
    query.addBindValue(vendorUsername);
    query.addBindValue(marketDate);
    query.addBindValue(categoryToString(category));

    return query.exec() && query.next();
}


bool SqliteRepositoryImplementor::waitlistEntryExistsForDate(const QString& vendorUsername,
                                                             const QString& marketDate) const
{
    QSqlQuery query(db);
    query.prepare(R"(
        SELECT 1 FROM waitlist_entries
        WHERE vendor_username = ? AND market_date = ?
        LIMIT 1;
    )");
    query.addBindValue(vendorUsername);
    query.addBindValue(marketDate);

    return query.exec() && query.next();
}

bool SqliteRepositoryImplementor::insertWaitlistEntry(const WaitlistEntry& entry)
{
    QSqlQuery query(db);
    query.prepare(R"(
        INSERT INTO waitlist_entries (vendor_username, market_date, category, joined_at)
        VALUES (?, ?, ?, ?);
    )");
    query.addBindValue(entry.getVendorUsername());
    query.addBindValue(entry.getMarketDate());
    query.addBindValue(categoryToString(entry.getCategory()));
    query.addBindValue(entry.getJoinedAt());

    if (!query.exec()) {
        qWarning() << "Insert waitlist failed:" << query.lastError().text();
        return false;
    }

    return true;
}

bool SqliteRepositoryImplementor::deleteWaitlistEntry(const QString& vendorUsername,
                                                     const QString& marketDate,
                                                     VendorCategory category)
{
    QSqlQuery query(db);
    query.prepare(R"(
        DELETE FROM waitlist_entries
        WHERE vendor_username = ? AND market_date = ? AND category = ?;
    )");
    query.addBindValue(vendorUsername);
    query.addBindValue(marketDate);
    query.addBindValue(categoryToString(category));

    if (!query.exec()) {
        qWarning() << "Delete waitlist failed:" << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

QList<WaitlistEntry> SqliteRepositoryImplementor::getWaitlistEntriesForDate(const QString& marketDate) const
{
    QList<WaitlistEntry> result;
    QSqlQuery query(db);
    query.prepare(R"(
        SELECT * FROM waitlist_entries
        WHERE market_date = ?
        ORDER BY joined_at ASC;
    )");
    query.addBindValue(marketDate);

    if (query.exec()) {
        while (query.next()) {
            result.append(createWaitlistEntryFromQuery(query));
        }
    } else {
        qWarning() << "Query failed:" << query.lastError().text();
    }

    return result;
}

QList<WaitlistEntry> SqliteRepositoryImplementor::getWaitlistEntriesForDateAndCategory(const QString& marketDate,
                                                                                       VendorCategory category) const
{
    QList<WaitlistEntry> result;
    QSqlQuery query(db);
    query.prepare(R"(
        SELECT * FROM waitlist_entries
        WHERE market_date = ? AND category = ?
        ORDER BY joined_at ASC;
    )");
    query.addBindValue(marketDate);
    query.addBindValue(categoryToString(category));

    if (query.exec()) {
        while (query.next()) {
            result.append(createWaitlistEntryFromQuery(query));
        }
    } else {
        qWarning() << "Query failed:" << query.lastError().text();
    }

    return result;
}

QList<WaitlistEntry> SqliteRepositoryImplementor::getWaitlistEntriesForVendor(const QString& vendorUsername) const
{
    QList<WaitlistEntry> result;
    QSqlQuery query(db);
    query.prepare(R"(
        SELECT * FROM waitlist_entries
        WHERE vendor_username = ?
        ORDER BY market_date, joined_at ASC;
    )");
    query.addBindValue(vendorUsername);

    if (query.exec()) {
        while (query.next()) {
            result.append(createWaitlistEntryFromQuery(query));
        }
    } else {
        qWarning() << "Query failed:" << query.lastError().text();
    }

    return result;
}


bool SqliteRepositoryImplementor::addNotification(const Notification& notification)
{
    QSqlQuery query(db);
    query.prepare(R"(
        INSERT INTO notifications (vendor_username, sender_username, message, category, sent_at)
        VALUES (?, ?, ?, ?, ?);
    )");

    QString categoryString = "System";
    if (notification.getCategory() == NotificationCategory::Global) {
        categoryString = "Global";
    } else if (notification.getCategory() == NotificationCategory::Personal) {
        categoryString = "Personal";
    }

    query.addBindValue(notification.getVendorUsername().isEmpty()
                       ? QVariant(QVariant::String)
                       : QVariant(notification.getVendorUsername()));

    query.addBindValue(notification.getSenderUsername().isEmpty()
                       ? QVariant(QVariant::String)
                       : QVariant(notification.getSenderUsername()));

    query.addBindValue(notification.getMessage());
    query.addBindValue(categoryString);
    query.addBindValue(notification.getSentAt());

    if (!query.exec()) {
        qWarning() << "Insert notification failed:" << query.lastError().text();
        return false;
    }

    return true;
}


QList<Notification> SqliteRepositoryImplementor::getNotifications(const QString& vendorUsername) const
{
    QList<Notification> result;
    QSqlQuery query(db);
    query.prepare(R"(
        SELECT * FROM notifications
        WHERE vendor_username = ?
        ORDER BY sent_at DESC;
    )");
    query.addBindValue(vendorUsername);

    if (query.exec()) {
        while (query.next()) {
            result.append(createNotificationFromQuery(query));
        }
    } else {
        qWarning() << "Query failed:" << query.lastError().text();
    }

    return result;
}

QList<Notification> SqliteRepositoryImplementor::getGlobalNotifications() const
{
    QList<Notification> result;
    QSqlQuery query(db);
    query.prepare(R"(
        SELECT * FROM notifications
        WHERE category = 'Global'
        ORDER BY sent_at DESC;
    )");

    if (query.exec()) {
        while (query.next()) {
            result.append(createNotificationFromQuery(query));
        }
    } else {
        qWarning() << "Query failed:" << query.lastError().text();
    }

    return result;
}

QList<Notification> SqliteRepositoryImplementor::getNotificationsForVendorFromSender(
    const QString& vendorUsername,
    const QString& senderUsername) const
{
    QList<Notification> result;
    QSqlQuery query(db);

    query.prepare(R"(
        SELECT * FROM notifications
        WHERE vendor_username = ?
          AND sender_username = ?
          AND category = 'Personal'
        ORDER BY sent_at DESC;
    )");

    query.addBindValue(vendorUsername);
    query.addBindValue(senderUsername);

    if (query.exec()) {
        while (query.next()) {
            result.append(createNotificationFromQuery(query));
        }
    } else {
        qWarning() << "Query failed:" << query.lastError().text();
    }

    return result;
}


bool SqliteRepositoryImplementor::sendNotificationsToMultiple(const QList<QString>& vendorUsernames,
                                                             const QString& message,
                                                             NotificationCategory category,
                                                             const QString& senderUsername)
{
    bool allSucceeded = true;
    for (const QString& username : vendorUsernames) {
        Notification n(username, message, category, senderUsername);
        if (!addNotification(n)) {
            allSucceeded = false;
        }
    }
    return allSucceeded;
}



// ==== booking Stuff ====
int SqliteRepositoryImplementor::getFoodSpotsAvailable(MarketDate& marketDate) const
{
    QSqlQuery query(db);
    int capacity = 0;
    int booked = 0;
    query.prepare("SELECT food_capacity FROM market_dates WHERE date = :date");
    qDebug()<<"DAte"<<marketDate.getDate();
    query.bindValue(":date", marketDate.getDate());
    
    if (query.exec() && query.next()) {
        capacity = query.value(0).toInt();
    }

    query.prepare("SELECT COUNT(*) FROM stalls WHERE market_date = :date AND category = 'Food'");
    query.bindValue(":date", marketDate.getDate());
    
    if (query.exec() && query.next()) {
        booked = query.value(0).toInt();
    }

    return capacity - booked;
}

int SqliteRepositoryImplementor::getArtisanSpotsAvailable(MarketDate& marketDate) const
{
    QSqlQuery query(db);
    int capacity = 0;
    int booked = 0;
    query.prepare("SELECT artisan_capacity FROM market_dates WHERE date = :date");
    query.bindValue(":date", marketDate.getDate());
    
    if (query.exec() && query.next()) {
        capacity = query.value(0).toInt();
    }

    query.prepare("SELECT COUNT(*) FROM stalls WHERE market_date = :date AND category = 'Artisan'");
    query.bindValue(":date", marketDate.getDate());
    
    if (query.exec() && query.next()) {
        booked = query.value(0).toInt();
    }

    return capacity - booked;

}

bool SqliteRepositoryImplementor::isStallSpotsAvailable(VendorCategory category, MarketDate& marketDate)
{
    if (category == VendorCategory::Artisan) {
        return getArtisanSpotsAvailable(marketDate) > 0;
    } else if (category == VendorCategory::Food) {
        return getFoodSpotsAvailable(marketDate) > 0;
    }
    return false;
}

bool SqliteRepositoryImplementor::isVendorBooked(VendorCategory category, const QString& vendorName, MarketDate& date)
{
    QSqlQuery query(db);
    
    query.prepare(R"(
        SELECT COUNT(*) 
        FROM stalls 
        WHERE vendor_username = :username 
          AND market_date = :date
          AND category = :category
    )");

    query.bindValue(":username", vendorName);
    query.bindValue(":date", date.getDate());
    query.bindValue(":category", categoryToString(category));

    if (query.exec() && query.next()) {
        int count = query.value(0).toInt();
        return count > 0;
    }

    return false;
}


bool SqliteRepositoryImplementor::addFoodStall(Stall* stall, MarketDate& marketDate)
{
    QSqlQuery query(db);
    
    query.prepare(R"(
        INSERT INTO stalls (vendor_username, market_date, category, booking_time)
        VALUES (:username, :date, 'Food', :time)
    )");

    query.bindValue(":username", stall->getVendor());
    query.bindValue(":date", marketDate.getDate());
    query.bindValue(":time", stall->getBookingTime());

    if (!query.exec()) {
        if (query.lastError().nativeErrorCode() == "19") {
            qDebug() << "This vendor is already booked for this date!";
        } else {
            qDebug() << "Booking failed:" << query.lastError().text();
        }
        return false;
    }

    qDebug() << "Food Stall successfully booked for" << stall->getVendor() << "on" << marketDate.getDate();
    return true;
}


bool SqliteRepositoryImplementor::addArtisanStall(Stall* stall, MarketDate& marketDate)
{
    QSqlQuery query(db);
    
    query.prepare(R"(
        INSERT INTO stalls (vendor_username, market_date, category, booking_time)
        VALUES (:username, :date, 'Artisan', :time)
    )");

    query.bindValue(":username", stall->getVendor());
    query.bindValue(":date", marketDate.getDate());
    query.bindValue(":time", stall->getBookingTime());

    if (!query.exec()) {
        qDebug() << "Artisan Stall booking error " << stall->getVendor() << "on" << marketDate.getDate();
        
        return false;
    }

    qDebug() << "Artisan Stall successfully booked for" << stall->getVendor() << "on" << marketDate.getDate();
    return true;
}

Stall* SqliteRepositoryImplementor::getVendorStall(VendorCategory category, const QString& vendorName, MarketDate& marketDate)
{
    QSqlQuery query(db);
    if (category == VendorCategory::Artisan) {
        for (Stall* stall : getArtisanStalls(marketDate)) {
            if (stall && stall->getVendor() == vendorName) {
                return stall;
            }
        }
    } else if (category == VendorCategory::Food) {
        for (Stall* stall : getFoodStalls(marketDate)) {
            if (stall && stall->getVendor() == vendorName) {
                return stall;
            }
        }
    }
    return nullptr;
}

QList<Stall*> SqliteRepositoryImplementor::getFoodStalls(MarketDate& marketDate) 
{
    QList<Stall*> foodStalls;
    QSqlQuery query(db);
    query.prepare(R"(
        select * from stalls where category='Food' and market_date=:date;    
    )");
    query.bindValue(":date", marketDate.getDate());
     if (!query.exec()) {
        qDebug() << "getFoodStallsFailed:" << query.lastError().text();
        return foodStalls;
    }
    while (query.next()) {
        QString username = query.value("vendor_username").toString();
        QString bookingTime = query.value("booking_time").toString();
        VendorCategory type = VendorCategory::Artisan;

        Stall* newStall = new Stall(username, type, bookingTime, &marketDate);
        foodStalls.append(newStall);
    
    }
    
    return foodStalls;
}

QList<Stall*> SqliteRepositoryImplementor::getArtisanStalls(MarketDate& marketDate)
{
    QList<Stall*> artisanStalls;
    QSqlQuery query(db);
    
    query.prepare(R"(
        select * from stalls where category='Artisan' and market_date=:date;    
    )");
    query.bindValue(":date", marketDate.getDate());
     if (!query.exec()) {
        qDebug() << "getArtisansStallsFailed:" << query.lastError().text();   
        return artisanStalls;
    }
    //make from the rows returned all the artisan stalls

    while (query.next()) {
        QString username = query.value("vendor_username").toString();
        QString bookingTime = query.value("booking_time").toString();
        VendorCategory type = VendorCategory::Artisan;

        Stall* newStall = new Stall(username, type, bookingTime, &marketDate);
        artisanStalls.append(newStall);
    
    }

    return artisanStalls;
}


bool SqliteRepositoryImplementor::removeFoodStall(Stall* stall, MarketDate& marketDate)
{
    QSqlQuery query(db);
    query.prepare(R"(
        DELETE FROM stalls 
        WHERE vendor_username = :username 
          AND market_date = :date 
          AND category = 'Food'
    )");

    query.bindValue(":username", stall->getVendor());
    query.bindValue(":date", marketDate.getDate());

    if (!query.exec()) {
        qDebug() << "Failed to remove food stall:" << query.lastError().text();
        return false;
    }

    if (query.numRowsAffected() == 0) {
        qDebug() << "Warning: No matching food stall found to delete for" << stall->getVendor();
        return false;
    }

    qDebug() << "Successfully removed Food stall for" << stall->getVendor() << "on" << marketDate.getDate();
    return true;
}

bool SqliteRepositoryImplementor::removeArtisanStall(Stall* stall, MarketDate& marketDate)
{
    QSqlQuery query(db);
    query.prepare(R"(
        DELETE FROM stalls 
        WHERE vendor_username = :username 
          AND market_date = :date 
          AND category = 'Artisan'
    )");

    query.bindValue(":username", stall->getVendor());
    query.bindValue(":date", marketDate.getDate());

    if (!query.exec()) {
        qDebug() << "Failed to remove artisan stall:" << query.lastError().text();
        return false;
    }

    if (query.numRowsAffected() == 0) {
        qDebug() << "Warning: No matching artisan stall found to delete for" << stall->getVendor();
        return false;
    }

    qDebug() << "Successfully removed artisan stall for" << stall->getVendor() << "on" << marketDate.getDate();
    return true;
}


// ======== OBJECT FACTORIES ========
Vendor* SqliteRepositoryImplementor::createVendorFromQuery(const QSqlQuery& query) const
{
    QString username = query.value("username").toString();
    QString name = query.value("name").toString();
    QString email = query.value("email").toString();
    QString phone = query.value("phone").toString();
    QString businessName = query.value("business_name").toString();
    QString mailingAddress = query.value("mailing_address").toString();
    QString catStr = query.value("category").toString();

    VendorCategory category = stringToCategory(catStr);

    // Fetch compliance document
    ComplianceDocument* compliance = nullptr;
    QSqlQuery compQuery(db);
    compQuery.prepare("SELECT * FROM compliance_documents WHERE vendor_username = ?");
    compQuery.addBindValue(username);

    if (compQuery.exec() && compQuery.next()) {
        QString compType = compQuery.value("compliance_type").toString();
        QString compNum = compQuery.value("document_number").toString();
        QString compDetails = compQuery.value("details").toString();
        QString compExpiry = compQuery.value("expiry_date").toString();

        compliance = new ComplianceDocument(
            stringToCategory(compType),
            compNum,
            compDetails,
            compExpiry
        );
    }

    return new Vendor(name, username, phone, email, businessName, mailingAddress, category, compliance);
}


User* SqliteRepositoryImplementor::createUserFromQuery(const QSqlQuery& query) const
{
    QString username = query.value("username").toString();
    QString name = query.value("name").toString();
    QString email = query.value("email").toString();
    QString phone = query.value("phone").toString();
    QString userType = query.value("user_type").toString();

    if (userType == "Vendor") {
        return createVendorFromQuery(query);
    } else if (userType == "MarketOperator") {
        return new MarketOperator(name, username, phone, email);
    } else if (userType == "SystemAdministrator") {
        return new SystemAdministrator(name, username, phone, email);
    }

    return nullptr;
}


WaitlistEntry SqliteRepositoryImplementor::createWaitlistEntryFromQuery(const QSqlQuery& query) const
{
    QString vendorUsername = query.value("vendor_username").toString();
    QString marketDate = query.value("market_date").toString();
    QString catStr = query.value("category").toString();
    QDateTime joinedAt = query.value("joined_at").toDateTime();

    return WaitlistEntry(vendorUsername, marketDate, stringToCategory(catStr), joinedAt);
}

Notification SqliteRepositoryImplementor::createNotificationFromQuery(const QSqlQuery& query) const
{
    QString vendorUsername = query.value("vendor_username").toString();
    QString senderUsername = query.value("sender_username").toString();
    QString message = query.value("message").toString();
    QString catStr = query.value("category").toString();
    QDateTime sentAt = query.value("sent_at").toDateTime();

    NotificationCategory category = NotificationCategory::System;
    if (catStr == "Global") {
        category = NotificationCategory::Global;
    } else if (catStr == "Personal") {
        category = NotificationCategory::Personal;
    }

    return Notification(vendorUsername, message, category, senderUsername, sentAt);
}





// ===== CREATE DB TABLES ======

void SqliteRepositoryImplementor::createTables()
{
    QSqlQuery query(db);

    // Users table
    query.exec(R"(
        CREATE TABLE IF NOT EXISTS users (
            username TEXT PRIMARY KEY,
            name TEXT NOT NULL,
            email TEXT NOT NULL,
            phone TEXT NOT NULL,
            user_type TEXT NOT NULL
        );
    )");

    // Vendors table
    query.exec(R"(
        CREATE TABLE IF NOT EXISTS vendors (
            username TEXT PRIMARY KEY,
            business_name TEXT NOT NULL,
            mailing_address TEXT NOT NULL,
            category TEXT NOT NULL,
            FOREIGN KEY(username) REFERENCES users(username) ON DELETE CASCADE
        );
    )");

    // Compliance table
    query.exec(R"(
        CREATE TABLE IF NOT EXISTS compliance_documents (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            vendor_username TEXT NOT NULL UNIQUE,
            compliance_type TEXT NOT NULL,
            document_number TEXT NOT NULL,
            details TEXT NOT NULL,
            expiry_date TEXT NOT NULL,
            FOREIGN KEY(vendor_username) REFERENCES vendors(username) ON DELETE CASCADE
        );
    )");

    // Market dates table
    query.exec(R"(
        CREATE TABLE IF NOT EXISTS market_dates (
            date TEXT PRIMARY KEY,
            food_capacity INTEGER NOT NULL,
            artisan_capacity INTEGER NOT NULL
        );
    )");

    // Waitlist table
    query.exec(R"(
        CREATE TABLE IF NOT EXISTS waitlist_entries (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            vendor_username TEXT NOT NULL,
            market_date TEXT NOT NULL,
            category TEXT NOT NULL,
            joined_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
            UNIQUE(vendor_username, market_date, category),
            FOREIGN KEY(vendor_username) REFERENCES vendors(username) ON DELETE CASCADE
        );
    )");

    // Notifications table
    query.exec(R"(
        CREATE TABLE IF NOT EXISTS notifications (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            vendor_username TEXT,
            sender_username TEXT,
            message TEXT NOT NULL,
            category TEXT NOT NULL,
            sent_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY(vendor_username) REFERENCES vendors(username) ON DELETE CASCADE,
            FOREIGN KEY(sender_username) REFERENCES users(username) ON DELETE CASCADE
        );
    )");

    // Stalls table
    query.exec(R"(
        CREATE TABLE IF NOT EXISTS stalls (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            vendor_username TEXT NOT NULL,
            market_date TEXT NOT NULL,
            category TEXT NOT NULL,
            booking_time TEXT NOT NULL,
            UNIQUE(vendor_username, market_date),
            FOREIGN KEY(vendor_username) REFERENCES vendors(username) ON DELETE CASCADE,
            FOREIGN KEY(market_date) REFERENCES market_dates(date) ON DELETE CASCADE
        );
    )");

    qDebug() << "Tables created/verified";
}



void SqliteRepositoryImplementor::initializeTables() {
    QSqlQuery query(db);

    // 1. SAFETY CHECK: Don't insert if they already exist!
    query.exec("SELECT COUNT(*) FROM users");
    if (query.next() && query.value(0).toInt() > 0) {
        qDebug() << "Database already has data. Skipping initialization.";
        return;
    }

    qDebug() << "Inserting default data...";

    // 2. Wrap inserts in a transaction (makes it fast and safe)
    db.transaction();

    // 3. Execute EACH block separately!
    query.exec(R"(
        INSERT INTO users (username, name, email, phone, user_type) VALUES
        ('rapha-pro', 'Raphael Onana', 'raphael@market.com', '555-1001', 'Vendor'),
        ('izuamadi', 'Izuchukwu Amadi', 'izuchukwu@market.com', '555-1002', 'Vendor'),
        ('cynthiab', 'Cynthia Brown', 'cynthia@market.com', '555-1003', 'Vendor'),
        ('danielg', 'Daniel Green', 'daniel@market.com', '555-1004', 'Vendor'),
        ('fargolazi', 'Fargol Azimi', 'fargol@market.com', '555-2001', 'Vendor'),
        ('juanm', 'Juan Marulanda', 'juan@market.com', '555-2002', 'Vendor'),
        ('gracel', 'Grace Lee', 'grace@market.com', '555-2003', 'Vendor'),
        ('henryw', 'Henry Walker', 'henry@market.com', '555-2004', 'Vendor'),
        ('marketop', 'Market Operator', 'operator@market.com', '555-3001', 'MarketOperator'),
        ('sysadmin', 'System Administrator', 'admin@market.com', '555-4001', 'SystemAdministrator');
    )");

    query.exec(R"(
        INSERT INTO vendors (username, business_name, mailing_address, category) VALUES
        ('rapha-pro', 'Raphael Fresh Foods', '12 Maple Street', 'Food'),
        ('izuamadi', 'Izuchukwu Farm Kitchen', '45 Oak Avenue', 'Food'),
        ('cynthiab', 'Cynthia Organics', '78 Pine Road', 'Food'),
        ('danielg', 'Green Harvest', '30 Cedar Lane', 'Food'),
        ('fargolazi', 'Fargol Artisan Crafts', '14 Birch Street', 'Artisan'),
        ('juanm', 'Juan Handmade Goods', '90 Willow Drive', 'Artisan'),
        ('gracel', 'Grace Studio Works', '22 Spruce Court', 'Artisan'),
        ('henryw', 'Walker Woodcraft', '61 Elm Street', 'Artisan');
    )");

    query.exec(R"(
        INSERT INTO compliance_documents (vendor_username, compliance_type, document_number, details, expiry_date) VALUES
        ('rapha-pro', 'Food', 'EF774637', 'City of Hintonville Business Licence', '2027-04-15'),
        ('izuamadi', 'Food', 'EF776346', 'City of Hintonville Business Licence', '2027-04-15'),
        ('cynthiab', 'Food', 'EF774333', 'City of Hintonville Business Licence', '2027-04-15'),
        ('danielg', 'Food', 'EF772226', 'City of Hintonville Business Licence', '2027-04-15'),
        ('fargolazi', 'Artisan', 'EF7762343', 'City of Hintonville Business Licence', '2027-04-15'),
        ('juanm', 'Artisan', 'EF734333', 'City of Hintonville Business Licence', '2027-04-15'),
        ('gracel', 'Artisan', 'EF734332', 'City of Hintonville Business Licence', '2027-03-15'),
        ('henryw', 'Artisan', 'EF776111', 'City of Hintonville Business Licence', '2027-03-15');
    )");

    query.exec(R"(
        INSERT INTO market_dates (date, food_capacity, artisan_capacity) VALUES
        ('2026-05-04', 2, 2),
        ('2026-05-11', 2, 2),
        ('2026-05-18', 2, 2),
        ('2026-05-25', 2, 2);
    )");

    // Save everything to the file
    if (!db.commit()) {
        qDebug() << "Failed to commit data:" << query.lastError().text();
    } else {
        qDebug() << "Database initialized successfully!";
    }

    qDebug() << "\n--- Verifying Users in Database ---";
    query.exec("SELECT username, name, user_type FROM users");
    
    // Loop through the results and print them using qDebug
    while (query.next()) {
        QString user = query.value("username").toString();
        QString name = query.value("name").toString();
        QString type = query.value("user_type").toString();
        
        qDebug() << "Loaded User -> Username:" << user << "| Name:" << name << "| Type:" << type;
    }
    qDebug() << "-----------------------------------\n";
}