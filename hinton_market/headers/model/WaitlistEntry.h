#ifndef WAITLISTENTRY_H
#define WAITLISTENTRY

#include "./headers/model/Vendor.h"
#include "./headers/model/MarketDate.h"

class WaitlistEntry {
    WaitlistEntry(int pos, Vendor* vendor, MarketDate* marketDate);

public:
    int getPos() const;
    int getVendor() const;
    int getMarketDate() const;
private:
    int pos; // position in the queue
    Vendor* vendor;
    MarketDate* marketDate;
};

#endif
