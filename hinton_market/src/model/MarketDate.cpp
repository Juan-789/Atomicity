#include "./../../headers/model/MarketDate.h"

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

bool MarketDate::isVendorBooked(VendorCategory category, const QString& vendorName) {
    // check if the vendor already booked in this market date
    if (category == VendorCategory::Artisan) {
        for (Stall* stall : getArtisanStalls()) {
            if (stall->getVendor() == vendorName) {
                return true;
            }
        }
    } else if (category == VendorCategory::Food){
        for (Stall* stall : getFoodStalls()) {
            if (stall->getVendor() == vendorName) {
                return true;
            }
        }
    }
    
    return false;
}

bool MarketDate::isStallSpotsAvailable(VendorCategory category){
    if (category == VendorCategory::Artisan) {
        return (getArtisanSpotsAvailable()>0);
    } else if (category == VendorCategory::Food) {
        return (getFoodSpotsAvailable()>0);
    }
    return false; //wasnt artisan or food
}


const QVector<Stall*>& MarketDate::getFoodStalls() const {
    return foodStalls;
}

const QVector<Stall*>& MarketDate::getArtisanStalls() const {
    return artisanStalls;
}

bool MarketDate::addFoodStall(Stall* stall) {
    if (stall == nullptr)
        return false;

    if (!decrementFoodStalls())
        return false;

    foodStalls.append(stall);
    return true;
}

bool MarketDate::addArtisanStall(Stall* stall) {
    if (stall == nullptr)
        return false;

    if (!decrementArtisanStalls())
        return false;

    artisanStalls.append(stall);
    return true;
}

bool MarketDate::removeFoodStall(Stall* stall) {
    int index = foodStalls.indexOf(stall);
    if (index == -1)
        return false;

    foodStalls.removeAt(index);
    incrementFoodStalls();
    return true;
}

bool MarketDate::removeArtisanStall(Stall* stall) {
    int index = artisanStalls.indexOf(stall);
    if (index == -1)
        return false;

    artisanStalls.removeAt(index);
    incrementArtisanStalls();
    return true;
}

Stall* MarketDate::getVendorStall(VendorCategory category, const QString& vendorName) {
    if (category == VendorCategory::Artisan) {
        for (Stall* stall : artisanStalls) {
            if (stall->getVendor() == vendorName) {
                return stall; // Found it! Return the actual object.
            }
        }
    } 
    else if (category == VendorCategory::Food) {
        for (Stall* stall : foodStalls) {
            if (stall->getVendor() == vendorName) {
                return stall; 
            }
        }
    }
    return nullptr; // Not found
}