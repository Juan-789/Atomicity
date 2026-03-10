#ifndef WAITLISTENTRY_H
#define WAITLISTENTRY_H

#include "Vendor.h"
#include "MarketDate.h"

class WaitlistEntry {

public:
    WaitlistEntry(int pos, Vendor* vendor, MarketDate* marketDate);

    int getPos() const;
    void setPos(int newPos);
    const Vendor* getVendor() const;
    const MarketDate* getMarketDate() const;

private:
    int pos; // position in the queue
    Vendor* vendor;
    MarketDate* marketDate;

    // why a marketDate here?
    // the entry can stand alone (e.g. dashboard shows "user A is on waitlist for May 4th")
};

#endif
