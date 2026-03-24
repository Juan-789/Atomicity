#ifndef WAITLISTENTRY_H
#define WAITLISTENTRY_H

#include "Vendor.h"
#include "MarketDate.h"

class WaitlistEntry {

public:
    WaitlistEntry(int pos = 0, Vendor* vendor = nullptr, MarketDate* marketDate = nullptr);

    int getPos() const;
    void setPos(int newPos);
    Vendor* getVendor() const;
    const MarketDate* getMarketDate() const;
    Vendor* getFirst();

private:
    int pos; // position in the queue
    Vendor* vendor;
    MarketDate* marketDate;

    // why a marketDate here?
    // the entry can stand alone (e.g. dashboard shows "user A is on waitlist for May 4th")
};

#endif
