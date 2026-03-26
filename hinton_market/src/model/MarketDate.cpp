#include "./../../headers/model/MarketDate.h"

MarketDate::MarketDate(const QString& date)
    : date(date)
{}

QString MarketDate::getDate() const {
    return date;
}
