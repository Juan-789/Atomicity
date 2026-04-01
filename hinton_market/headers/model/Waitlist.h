#ifndef WAITLIST_H
#define WAITLIST_H

#include "WaitlistEntry.h"
#include "Vendor.h"
#include "VendorCategory.h"
#include "MarketDate.h"
#include <memory>
#include <queue>

class Waitlist {

public:
    Waitlist(VendorCategory category, MarketDate* marketDate);

    VendorCategory getCategory() const;
    const MarketDate* getMarketDate() const;
    int getNumPlacement() const; // number of people in the waitlist
    int isInWaitlist(const QString& username);  // returns position in array, else return -1
    bool addToWaitlist(Vendor* vendor, MarketDate* marketDate);
    int optOutOfWaitlist(const Vendor* vendor);
    Vendor* getFirst();

private:
    VendorCategory category;
    MarketDate* marketDate;
    std::deque<std::unique_ptr<WaitlistEntry>> queue;

    // would have used <QQueue> instead but Qt's queue interface
    // is not aware and does not no how to deal with smart pointers
};

#endif
