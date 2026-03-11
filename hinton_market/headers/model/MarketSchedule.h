#ifndef MARKETSCHEDULE_H
#define MARKETSCHEDULE_H

#include <QVector>
#include <QString>

#include "MarketDate.h"

class MarketSchedule {
public:
    MarketSchedule();
    ~MarketSchedule();

    void addMarketDate(MarketDate* marketDate);

    QVector<MarketDate*> getMarketDates() const;
    MarketDate* findMarketDate(const QString& date) const;

private:
    QVector<MarketDate*> marketDates;   // All market dates in the schedule
};

#endif