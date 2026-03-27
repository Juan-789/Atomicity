#ifndef DATAREPOSITORY_H
#define DATAREPOSITORY_H

#include <QString>
#include "RepositoryImplementor.h"
#include "../model/User.h"
#include "../model/Vendor.h"
#include "../model/MarketSchedule.h"
#include "../control/WaitlistControl.h"

class DataRepository {
public:
    DataRepository(RepositoryImplementor* implementor);
    ~DataRepository();

    User* findUserByNameOrUsername(const QString& text) const;
    QList<Vendor*> getVendors() const;

    MarketSchedule* getSchedule() const;
    MarketDate* getMarketDate(const QString& date) const;
    WaitlistControl* getWaitlistControl() const;

private:
    void initializeMarketSchedule();

    RepositoryImplementor* implementor;
    MarketSchedule* schedule;
    WaitlistControl* waitlistControl;
};

#endif
