#include "./headers/model/MarketDate.h"

MarketDate::MarketDate(const QString& date, int num_foodStalls, int num_artisanStalls)
    : date(date), num_foodStalls(num_foodStalls), num_artisanStalls(num_artisanStalls)
{}

QString MarketDate::getDate() const {
    return date;
}

int MarketDate::getFoodSpotsAvailable() const {
    return num_foodStalls;
}


int MarketDate::getArtisanSpotsAvailable() const {
    return num_artisanStalls;
}


bool MarketDate::decrementFoodStalls() {
    if (num_foodStalls <= 0)
        return false;

    --num_foodStalls;

    return true;

}


bool MarketDate::decrementArtisanStalls() {
    if (num_artisanStalls <= 0)
        return false;

    --num_artisanStalls;

    return true;
}


void MarketDate::incrementFoodStalls() {
    ++num_foodStalls;
}


void MarketDate::incrementArtisanStalls() {
    ++num_artisanStalls;
}

bool MarketDate::isStallSpotsAvailable(VendorCategory::Artisan){
    return MarketDate.getArtisanSpotsAvailable>0
}

bool MarketDate::isStallSpotsAvailable(VendorCategory::Food){
    return MarketDate.getFoodSpotsAvailable>0
}