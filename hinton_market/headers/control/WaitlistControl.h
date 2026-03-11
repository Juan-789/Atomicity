#ifndef WAITLISTCONTROL_H
#define WAITLISTCONTROL_H

#include "headers/model/Waitlist.h"
#include "headers/model/Vendor.h"
#include "headers/model/MarketDate.h"
#include <QList>

class WaitlistControl {
public:
    WaitlistControl();
    ~WaitlistControl();

    // startup to register the 4 market dates x 2 categories = 8 waitlists
    void initializeWaitlists(const QList<MarketDate*>& dates);

    // Main operations
    bool addToWaitlist(Vendor* vendor, MarketDate* marketDate);
    int optOutOfWaitlist(Vendor* vendor, MarketDate* marketDate);
    int getPosition(Vendor* vendor, MarketDate* marketDate);

    // Returns the full waitlist for a given date + category (for dashboard view)
    Waitlist* getDateWaitlist(VendorCategory category, const QString& date);

    QList<Waitlist*> getVendorWaitlists(Vendor* vendor);

private:
    // contains the 8 total waitlists
    QList<Waitlist*> waitlists;

    // Helper: find the right waitlist
    Waitlist* findWaitlist(VendorCategory category, const QString& date);
    Waitlist* vendorExistsOnDateWaitlist(Vendor* vendor, const QString& date);
};

#endif
