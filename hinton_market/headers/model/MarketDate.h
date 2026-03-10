#ifndef MARKETDATE_H
#define MARKETDATE_H

#include <QString>
#include "VendorCategory.h"


class MarketDate {

public:
    MarketDate(const QString& date, int num_foodStalls, int num_artisanStalls);

    QString getDate() const;
    int getFoodSpotsAvailable() const;
    int getArtisanSpotsAvailable() const;
     //overloading over here
    bool isStallSpotsAvailable(VendorCategory::Artisan); //const maybe??
    bool isStallSpotsAvailable(VendorCategory::Food); //const maybe??
    bool decrementFoodStalls();
    bool decrementArtisanStalls();
    void incrementFoodStalls();
    void incrementArtisanStalls();

private:
    QString date; //ISO-format constraint: YYYY-MM-DD
    int num_foodStalls;
    int num_artisanStalls;
};

#endif
