#ifndef MARKETSCHEDULE_H
#define MARKETSCHEDULE_H

#include <QVector>
#include <QString>
#include <QList>

#include "MarketDate.h"

class MarketSchedule {
public:
    MarketSchedule();
    ~MarketSchedule();

    void addMarketDate(MarketDate* marketDate);

    QList<MarketDate*> getMarketDates() const;
    MarketDate* findMarketDate(const QString& date) const;

private:
    QList<MarketDate*> marketDates;   // All market dates in the schedule
};

#endif