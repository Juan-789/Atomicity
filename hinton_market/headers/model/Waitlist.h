#ifndef WAITLIST_H
#define WAITLIST_H

#include "./headers/model/WaitlistEntry.h"
#include <memory>
#include <QQueue>

class Waitlist {

public:
    Waitlist(const QString& category, MarketDate* marketDate);

    ~Waitlist();

    QString getCategory() const;
    const MarketDate* getMarketDate() const;
    int getNumPlacement() const; // number of people in the waitlist
    int isInWaitlist(const QString& username);  // returns position in array, else return -1
    bool addToWaitlist(Vendor* vendor, MarketDate* marketDate);
    int optOutOfWaitlist(const Vendor* vendor);

private:
    QString category;
    MarketDate* marketDate;
    QQueue<std::unique_ptr<WaitlistEntry>> queue;
};

#endif
