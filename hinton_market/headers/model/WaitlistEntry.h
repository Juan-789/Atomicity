#ifndef WAITLISTENTRY_H
#define WAITLISTENTRY_H

#include "./headers/model/Vendor.h"
#include "./headers/model/MarketDate.h"

class WaitlistEntry {

public:
    WaitlistEntry(int pos, const Vendor* vendor, const MarketDate* marketDate);

    int getPos() const;
    const Vendor* getVendor() const;
    const MarketDate* getMarketDate() const;
    void changeWaitlistPos(int newPos);

private:
    int pos; // position in the queue
    Vendor* vendor;
    MarketDate* marketDate;
};

#endif
