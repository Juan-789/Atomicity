#include "./headers/model/WaitlistEntry.h"

WaitlistEntry::WaitlistEntry(int pos, Vendor* vendor, MarketDate* marketDate)
    : pos(pos), vendor(vendor), marketDate(marketDate)
{}


int WaitlistEntry::getPos() const {
    return pos;
}


const Vendor* WaitlistEntry::getVendor() const {
    return vendor;
}


const MarketDate* WaitlistEntry::getMarketDate() const {
    return marketDate;
}

void WaitlistEntry::setPos(int newPos) {
    if (pos > 0)
        pos = newPos;
}
