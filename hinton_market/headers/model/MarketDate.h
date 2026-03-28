#ifndef MARKETDATE_H
#define MARKETDATE_H

#include <QString>
#include <QVector>

#include "Stall.h"
#include "VendorCategory.h"


class MarketDate {

public:
    MarketDate(const QString& date);
    QString getDate() const;    

private:
    QString date; // ISO-format constraint: YYYY-MM-DD

};

#endif
