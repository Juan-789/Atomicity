#include "../../headers/repository/InMemoryRepositoryImplementor.h"

InMemoryRepositoryImplementor::InMemoryRepositoryImplementor() {
    loadDefaultUsers();
}

InMemoryRepositoryImplementor::~InMemoryRepositoryImplementor() {
    for (User* user : users) {
        delete user;
    }
}

User* InMemoryRepositoryImplementor::findUserByNameOrUsername(const QString& text) const {
    QString cleanedText = text.trimmed();

    for (User* user : users) {
        if (user->getName().compare(cleanedText, Qt::CaseInsensitive) == 0 ||
            user->getUsername().compare(cleanedText, Qt::CaseInsensitive) == 0) {
            return user;
        }
    }

    return nullptr;
}



// ---------------- waitlist ----------------

bool InMemoryRepositoryImplementor::waitlistEntryExists(const QString& vendorUsername,
                                                       const QString& marketDate,
                                                       VendorCategory category) const
{
    for (const WaitlistEntry& e : waitlistEntries) {
        if (e.getVendorUsername() == vendorUsername &&
            e.getMarketDate() == marketDate &&
            e.getCategory() == category) {
            return true;
        }
    }
    return false;
}

bool InMemoryRepositoryImplementor::waitlistEntryExistsForDate(const QString& vendorUsername,
                                                               const QString& marketDate) const
{
    for (const WaitlistEntry& e : waitlistEntries) {
        if (e.getVendorUsername() == vendorUsername &&
            e.getMarketDate() == marketDate) {
            return true;
        }
    }
    return false;
}

bool InMemoryRepositoryImplementor::insertWaitlistEntry(const WaitlistEntry& entry)
{
    if (waitlistEntryExists(entry.getVendorUsername(), entry.getMarketDate(), entry.getCategory())) {
        return false;
    }
    waitlistEntries.append(entry);
    return true;
}

bool InMemoryRepositoryImplementor::deleteWaitlistEntry(const QString& vendorUsername,
                                                       const QString& marketDate,
                                                       VendorCategory category)
{
    for (int i = 0; i < waitlistEntries.size(); i++) {
        const WaitlistEntry& e = waitlistEntries[i];
        if (e.getVendorUsername() == vendorUsername &&
            e.getMarketDate() == marketDate &&
            e.getCategory() == category) {
            waitlistEntries.removeAt(i);
            return true;
        }
    }
    return false;
}

QList<WaitlistEntry> InMemoryRepositoryImplementor::getWaitlistEntriesForDate(const QString& marketDate) const
{
    QList<WaitlistEntry> out;
    for (const WaitlistEntry& e : waitlistEntries) {
        if (e.getMarketDate() == marketDate) {
            out.append(e);
        }
    }
    return out;
}

QList<WaitlistEntry> InMemoryRepositoryImplementor::getWaitlistEntriesForDateAndCategory(const QString& marketDate,
                                                                                         VendorCategory category) const
{
    QList<WaitlistEntry> out;
    for (const WaitlistEntry& e : waitlistEntries) {
        if (e.getMarketDate() == marketDate && e.getCategory() == category) {
            out.append(e);
        }
    }
    return out;
}

QList<WaitlistEntry> InMemoryRepositoryImplementor::getWaitlistEntriesForVendor(const QString& vendorUsername) const
{
    QList<WaitlistEntry> out;
    for (const WaitlistEntry& e : waitlistEntries) {
        if (e.getVendorUsername() == vendorUsername) {
            out.append(e);
        }
    }
    return out;
}

// ---------------- notifications ----------------

bool InMemoryRepositoryImplementor::addNotification(const Notification& notification)
{
    notifications.append(notification);
    return true;
}

QList<Notification> InMemoryRepositoryImplementor::getNotifications(const QString& vendorUsername) const
{
    QList<Notification> out;
    for (const Notification& n : notifications) {
        if (!n.getVendorUsername().isEmpty() && n.getVendorUsername() == vendorUsername) {
            out.append(n);
        }
    }
    return out;
}

QList<Notification> InMemoryRepositoryImplementor::getGlobalNotifications() const
{
    QList<Notification> out;
    for (const Notification& n : notifications) {
        if (n.getCategory() == NotificationCategory::Global) {
            out.append(n);
        }
    }
    return out;
}



void InMemoryRepositoryImplementor::loadDefaultUsers() {
    if (!users.isEmpty()) {
        return;
    }

    users.append(new Vendor("Raphael Onana", "rapha-pro", "555-1001", "raphael@market.com",
                            "Raphael Fresh Foods", "12 Maple Street", VendorCategory::Food,
                            new ComplianceDocument(VendorCategory::Food, "EF774637", "City of Hintonville Business Licence", "2027-04-15")));

    users.append(new Vendor("Izuchukwu Amadi", "izuamadi", "555-1002", "izuchukwu@market.com",
                            "Izuchukwu Farm Kitchen", "45 Oak Avenue", VendorCategory::Food,
                            new ComplianceDocument(VendorCategory::Food, "EF776346", "City of Hintonville Business Licence", "2027-04-15")));

    users.append(new Vendor("Cynthia Brown", "cynthiab", "555-1003", "cynthia@market.com",
                            "Cynthia Organics", "78 Pine Road", VendorCategory::Food,
                            new ComplianceDocument(VendorCategory::Food, "EF774333", "City of Hintonville Business Licence", "2023-04-15")));

    users.append(new Vendor("Daniel Green", "danielg", "555-1004", "daniel@market.com",
                            "Green Harvest", "30 Cedar Lane", VendorCategory::Food,
                            new ComplianceDocument(VendorCategory::Food, "EF772226", "City of Hintonville Business Licence", "2027-04-15")));

    users.append(new Vendor("Fargol Azimi", "fargolazi", "555-2001", "fargol@market.com",
                            "Fargol Artisan Crafts", "14 Birch Street", VendorCategory::Artisan,
                            new ComplianceDocument(VendorCategory::Artisan, "EF7762343", "City of Hintonville Business Licence", "2026-04-15")));

    users.append(new Vendor("Juan Marulanda", "juanm", "555-2002", "juan@market.com",
                            "Juan Handmade Goods", "90 Willow Drive", VendorCategory::Artisan,
                            new ComplianceDocument(VendorCategory::Artisan, "EF734333", "City of Hintonville Business Licence", "2027-04-15")));

    users.append(new Vendor("Grace Lee", "gracel", "555-2003", "grace@market.com",
                            "Grace Studio Works", "22 Spruce Court", VendorCategory::Artisan,
                            new ComplianceDocument(VendorCategory::Artisan, "EF734332", "City of Hintonville Business Licence", "2022-03-15")));

    users.append(new Vendor("Henry Walker", "henryw", "555-2004", "henry@market.com",
                            "Walker Woodcraft", "61 Elm Street", VendorCategory::Artisan,
                            new ComplianceDocument(VendorCategory::Artisan, "EF776111", "City of Hintonville Business Licence", "2021-03-15")));

    users.append(new MarketOperator("Market Operator", "marketop", "555-3001", "operator@market.com"));
    users.append(new SystemAdministrator("System Administrator", "sysadmin", "555-4001", "admin@market.com"));
}