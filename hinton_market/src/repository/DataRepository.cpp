#include "../../headers/repository/DataRepository.h"

DataRepository::DataRepository(RepositoryImplementor* implementor)
    : implementor(implementor), schedule(new MarketSchedule()) {

    if (this->implementor != nullptr) {
        QList<MarketDate*> dates = this->implementor->getMarketDates();
        for (MarketDate* marketDate : dates) {
            schedule->addMarketDate(marketDate);
        }
    }
}

DataRepository::~DataRepository() {
    delete schedule;
    delete implementor;
}

User* DataRepository::findUserByNameOrUsername(const QString& text) const {
    return implementor->findUserByNameOrUsername(text);
}

MarketSchedule* DataRepository::getSchedule() const {
    return schedule;
}

MarketDate* DataRepository::getMarketDate(const QString& date) const {
    return schedule->findMarketDate(date);
}

void DataRepository::initializeMarketSchedule() {
    //maybe here add the 2?
    schedule->addMarketDate(new MarketDate("2026-05-04"));
    schedule->addMarketDate(new MarketDate("2026-05-11"));
    schedule->addMarketDate(new MarketDate("2026-05-18"));
    schedule->addMarketDate(new MarketDate("2026-05-25"));
}


QList<Vendor*> DataRepository::getVendors() const {
    QList<Vendor*> vendors;

    QList<User*> users = implementor->getUsers();
    for (User* user : users) {
        Vendor* vendor = dynamic_cast<Vendor*>(user);
        if (vendor != nullptr) {
            vendors.append(vendor);
        }
    }

    return vendors;
}

MarketSchedule* DataRepository::getSchedule() const {
    return schedule;
}

MarketDate* DataRepository::getMarketDate(const QString& date) const {
    if (!implementor) return nullptr;
    return implementor->findMarketDate(date);
}

bool DataRepository::waitlistEntryExists(const QString& vendorUsername,
                                         const QString& marketDate,
                                         VendorCategory category) const
{
    if (!implementor) return false;
    return implementor->waitlistEntryExists(vendorUsername, marketDate, category);
}

bool DataRepository::waitlistEntryExistsForDate(const QString& vendorUsername,
                                                const QString& marketDate) const
{
    if (!implementor) return false;
    return implementor->waitlistEntryExistsForDate(vendorUsername, marketDate);
}

bool DataRepository::insertWaitlistEntry(const WaitlistEntry& entry)
{
    if (!implementor) return false;
    return implementor->insertWaitlistEntry(entry);
}

bool DataRepository::deleteWaitlistEntry(const QString& vendorUsername,
                                         const QString& marketDate,
                                         VendorCategory category)
{
    if (!implementor) return false;
    return implementor->deleteWaitlistEntry(vendorUsername, marketDate, category);
}

QList<WaitlistEntry> DataRepository::getWaitlistEntriesForDate(const QString& marketDate) const
{
    if (!implementor) return {};
    return implementor->getWaitlistEntriesForDate(marketDate);
}

QList<WaitlistEntry> DataRepository::getWaitlistEntriesForDateAndCategory(const QString& marketDate,
                                                                          VendorCategory category) const
{
    if (!implementor) return {};
    return implementor->getWaitlistEntriesForDateAndCategory(marketDate, category);
}

QList<WaitlistEntry> DataRepository::getWaitlistEntriesForVendor(const QString& vendorUsername) const
{
    if (!implementor) return {};
    return implementor->getWaitlistEntriesForVendor(vendorUsername);
}

bool DataRepository::addNotification(const Notification& notification) {
    return implementor && implementor->addNotification(notification);
}

QList<Notification> DataRepository::getNotifications(const QString& vendorUsername) const {
    if (!implementor) return {};
    return implementor->getNotifications(vendorUsername);
}

QList<Notification> DataRepository::getNotificationsForVendorFromSender(const QString& vendorUsername,
                                                                        const QString& senderUsername) const {
    if (!implementor) return {};
    return implementor->getNotificationsForVendorFromSender(vendorUsername, senderUsername);
}

QList<Notification> DataRepository::getGlobalNotifications() const {
    if (!implementor) return {};
    return implementor->getGlobalNotifications();
}

bool DataRepository::sendNotificationsToMultiple(const QList<QString>& vendorUsernames,
                                                 const QString& message,
                                                 NotificationCategory category,
                                                 const QString& senderUsername) {
    return implementor && implementor->sendNotificationsToMultiple(vendorUsernames, message, category, senderUsername);
}

int DataRepository::getFoodSpotsAvailable(MarketDate& marketDate) const {
    if (!implementor) return -1;
    return implementor->getFoodSpotsAvailable(marketDate);
}

int DataRepository::getArtisanSpotsAvailable(MarketDate& marketDate) const {
    if (!implementor) return -1;
    return implementor->getArtisanSpotsAvailable(marketDate);
}

bool DataRepository::isStallSpotsAvailable(VendorCategory category, MarketDate& marketDate) {
    if (!implementor) return false;
    if (category == VendorCategory::Artisan) {
        return getArtisanSpotsAvailable(marketDate) > 0;
    } else if (category == VendorCategory::Food) {
        return getFoodSpotsAvailable(marketDate) > 0;
    } else {
        return false;
    }
}

bool DataRepository::isVendorBooked(VendorCategory category, const QString& vendorName, MarketDate& marketDate) {
    if (!implementor) return false;
    return implementor->isVendorBooked(category, vendorName, marketDate);
}

Stall* DataRepository::getVendorStall(VendorCategory category, const QString& vendorName, MarketDate& marketDate) {
    if (!implementor) return nullptr;
    return implementor->getVendorStall(category, vendorName, marketDate);
}

QList<Stall*> DataRepository::getFoodStalls(MarketDate& marketDate) {
    static const QList<Stall*> emptyVector;
    if (!implementor) return emptyVector;
    return implementor->getFoodStalls(marketDate);
}

QList<Stall*> DataRepository::getArtisanStalls(MarketDate& marketDate) {
    static const QList<Stall*> emptyVector;
    if (!implementor) return emptyVector;
    return implementor->getArtisanStalls(marketDate);
}

bool DataRepository::addFoodStall(Stall* stall, MarketDate& marketDate) {
    if (!implementor) return false;
    return implementor->addFoodStall(stall, marketDate);
}

bool DataRepository::addArtisanStall(Stall* stall, MarketDate& marketDate) {
    if (!implementor) return false;
    return implementor->addArtisanStall(stall, marketDate);
}

bool DataRepository::removeFoodStall(Stall* stall, MarketDate& marketDate) {
    if (!implementor) return false;
    return implementor->removeFoodStall(stall, marketDate);
}

bool DataRepository::removeArtisanStall(Stall* stall, MarketDate& marketDate) {
    if (!implementor) return false;
    return implementor->removeArtisanStall(stall, marketDate);
}