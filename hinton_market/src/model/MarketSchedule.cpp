#include "../../headers/model/MarketSchedule.h"
#include "../../headers/model/MarketDate.h"

MarketSchedule::MarketSchedule() {
}

MarketSchedule::~MarketSchedule() {
    // Non-owning wrapper:
    // RepositoryImplementor owns the MarketDate objects.
}

void MarketSchedule::addMarketDate(MarketDate* marketDate) {
    if (marketDate != nullptr) {
        marketDates.append(marketDate);
    }
}

QList<MarketDate*> MarketSchedule::getMarketDates() const {
    return marketDates;
}

MarketDate* MarketSchedule::findMarketDate(const QString& date) const {
    for (MarketDate* marketDate : marketDates) {
        if (marketDate->getDate() == date) {
            return marketDate;
        }
    }

    return nullptr;
}