#ifndef DATAREPOSITORY_H
#define DATAREPOSITORY_H

#include <QString>
#include "RepositoryImplementor.h"
#include "../model/Vendor.h"
#include "../model/MarketSchedule.h"

class DataRepository {
public:
    DataRepository(RepositoryImplementor* implementor);
    ~DataRepository();

    Vendor* findVendorByNameOrUsername(const QString& text) const;

    MarketSchedule* getSchedule() const;
    MarketDate* getMarketDate(const QString& date) const;

private:
    void initializeMarketSchedule();

    RepositoryImplementor* implementor;
    MarketSchedule* schedule;
};

#endif