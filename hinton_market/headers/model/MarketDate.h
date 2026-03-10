#ifndef MARKETDATE_H
#define MARKETDATE_H

#include <QString>

class MarketDate {

public:
    MarketDate(const QString& date, int num_foodStalls, int num_artisanStalls);

    QString getDate() const;
    int getFoodSpotsAvailable() const;
    int getArtisanSpotsAvailable() const;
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
