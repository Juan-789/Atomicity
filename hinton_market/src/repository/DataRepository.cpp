#include "../../headers/repository/DataRepository.h"

DataRepository::DataRepository(RepositoryImplementor* implementor)
    : implementor(implementor), schedule(new MarketSchedule()), waitlistControl(nullptr) {

        initializeMarketSchedule();

        QVector<MarketDate*> vec = schedule->getMarketDates();
        QList<MarketDate*> list(vec.begin(), vec.end());

        waitlistControl = new WaitlistControl();
        waitlistControl->initializeWaitlists(list);
}

DataRepository::~DataRepository() {
    delete schedule;
    delete implementor;
}

Vendor* DataRepository::findVendorByNameOrUsername(const QString& text) const {
    return implementor->findVendorByNameOrUsername(text);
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
