#ifndef MARKETDATE_H
#define MARKETDATE_H

#include <QString>
#include <QVector>

#include "Stall.h"
#include "VendorCategory.h"


class MarketDate {

public:
    MarketDate(const QString& date, int num_foodStalls = 2, int num_artisanStalls = 2);

    QString getDate() const;
    int getFoodSpotsAvailable() const;
    int getArtisanSpotsAvailable() const;
     //overloading over here
    bool isStallSpotsAvailable(VendorCategory category); //const maybe??
    bool decrementFoodStalls();
    bool decrementArtisanStalls();
    void incrementFoodStalls();
    void incrementArtisanStalls();
    bool isVendorBooked(VendorCategory category, const QString& vendorName); //slow could be faster on storing the vendor and checking if the date there
    Stall* getVendorStall(VendorCategory category, const QString& vendorName); //slow could be faster on storing the vendor and checking if the date there

    const QVector<Stall*>& getFoodStalls() const;
    const QVector<Stall*>& getArtisanStalls() const;

    bool addFoodStall(Stall* stall);
    bool addArtisanStall(Stall* stall);

    bool removeFoodStall(Stall* stall);
    bool removeArtisanStall(Stall* stall);

private:
    QString date; // ISO-format constraint: YYYY-MM-DD
    int num_foodStalls;
    int num_artisanStalls;


    QVector<Stall*> foodStalls;
    QVector<Stall*> artisanStalls;
};

#endif
