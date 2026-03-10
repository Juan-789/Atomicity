#ifndef MARKETDATE_H
#define MARKETDATE_H

#include <QString>
#include <QVector>

class Stall;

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