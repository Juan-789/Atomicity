#include "../../headers/repository/DataRepository.h"
#include "../../headers/model/MarketDate.h"

DataRepository::DataRepository(RepositoryImplementor* implementor)
    : implementor(implementor), schedule(new MarketSchedule()) {

        initializeMarketSchedule();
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
    schedule->addMarketDate(new MarketDate("2026-05-04", 2, 2));
    schedule->addMarketDate(new MarketDate("2026-05-11", 2, 2));
    schedule->addMarketDate(new MarketDate("2026-05-18", 2, 2));
    schedule->addMarketDate(new MarketDate("2026-05-25", 2, 2));
}