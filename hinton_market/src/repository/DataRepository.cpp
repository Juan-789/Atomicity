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
