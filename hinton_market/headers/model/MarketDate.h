#ifndef MARKETDATE_H
#define MARKETDATE_H

#include <QString>

class MarketDate {
public:
    MarketDate(const QString& date);

    QString getDate() const;
    int getFoodSpotsAvailable() const;
    int getArtisanSpotsAvailable() const;
    void decrementFoodStalls();
    void decrementArtisanStalls();
    void incrementFoodStalls();
    void incrementArtisanStalls();

private:
    QString Date; //ISO-format constraint: YYYY-MM-DD
    int num_FoodStallAvailable;
    int num_ArtisanStallAvailable;
};

#endif
