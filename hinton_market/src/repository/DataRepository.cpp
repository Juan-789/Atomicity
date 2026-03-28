#include "../../headers/repository/DataRepository.h"

DataRepository::DataRepository(RepositoryImplementor* implementor)
    : implementor(implementor), schedule(new MarketSchedule()), waitlistControl(nullptr) {

        initializeMarketSchedule();

        QList<MarketDate*> list = schedule->getMarketDates();
       

        waitlistControl = new WaitlistControl();
        waitlistControl->initializeWaitlists(list);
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
    int numFoodStalls = 2;
    int numArtisanStalls = 2;

    schedule->addMarketDate(new MarketDate("2026-05-04", numFoodStalls, numArtisanStalls));
    schedule->addMarketDate(new MarketDate("2026-05-11", numFoodStalls, numArtisanStalls));
    schedule->addMarketDate(new MarketDate("2026-05-18", numFoodStalls, numArtisanStalls));
    schedule->addMarketDate(new MarketDate("2026-05-25", numFoodStalls, numArtisanStalls));
}


WaitlistControl* DataRepository::getWaitlistControl() const {
    return waitlistControl;
}



// ---- waitlist operations ----

bool DataRepository::waitlistEntryExists(const QString& vendorUsername,
                                        const QString& marketDate,
                                        VendorCategory category) const
{
    if (!implementor) return false;
    return implementor->waitlistEntryExists(vendorUsername, marketDate, category);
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

QList<WaitlistEntry> DataRepository::getWaitlistEntriesForDate(const QString& marketDate,
                                                              VendorCategory category) const
{
    if (!implementor) return {};
    return implementor->getWaitlistEntriesForDate(marketDate, category);
}

QList<WaitlistEntry> DataRepository::getWaitlistEntriesForVendor(const QString& vendorUsername) const
{
    if (!implementor) return {};
    return implementor->getWaitlistEntriesForVendor(vendorUsername);
}


// ---- notification forwards ----

bool DataRepository::addNotification(const Notification& notification)
{
    return implementor && implementor->addNotification(notification);
}

QList<Notification> DataRepository::getNotifications(const QString& vendorUsername) const
{
    if (!implementor) return {};
    return implementor->getNotifications(vendorUsername);
}

QList<Notification> DataRepository::getGlobalNotifications() const
{
    if (!implementor) return {};
    return implementor->getGlobalNotifications();
}
