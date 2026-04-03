#include "headers/repository/SqliteRepositoryImplementor.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <algorithm>

SqliteRepositoryImplementor::SqliteRepositoryImplementor(const QString& dbPath) {
    openDatabase(dbPath);
    createTables();
}


SqliteRepositoryImplementor::~SqliteRepositoryImplementor() {
    if (db.isOpen()) {
        db.close();
    }
}


bool SqliteRepositoryImplementor::openDatabase(const QString& dbPath)
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(dbPath);

    if (!db.open()) {
        qWarning() << "Failed to open database:" << db.lastError().text();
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
    // todo: Implement
}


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
        INSERT INTO notifications (vendor_username, message, category, sent_at)
        VALUES (?, ?, ?, ?);
    )");
    query.addBindValue(notification.getVendorUsername().isEmpty() ? QVariant(QVariant::String) : notification.getVendorUsername());
    query.addBindValue(notification.getMessage());
    query.addBindValue(notification.getCategory() == NotificationCategory::Global ? "Global" : "System");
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
        WHERE category = 'Global' OR vendor_username IS NULL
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
        return new MarketOperator(name, username, email, phone);
    } else if (userType == "SystemAdministrator") {
        return new SystemAdministrator(name, username, email, phone);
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
    QString message = query.value("message").toString();
    QString catStr = query.value("category").toString();
    QDateTime sentAt = query.value("sent_at").toDateTime();

    NotificationCategory category = (catStr == "Global") ? NotificationCategory::Global : NotificationCategory::System;

    return Notification(vendorUsername, message, category, sentAt);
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
            message TEXT NOT NULL,
            category TEXT NOT NULL,
            sent_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY(vendor_username) REFERENCES vendors(username) ON DELETE CASCADE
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
            FOREIGN KEY(vendor_username) REFERENCES vendors(username) ON DELETE CASCADE
        );
    )");

    qDebug() << "Tables created/verified";
}

