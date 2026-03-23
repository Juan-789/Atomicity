#ifndef WAITLIST_H
#define WAITLIST_H

#include "WaitlistEntry.h"
#include <memory>
#include <queue>

#include <QList>

#include "WaitlistEntry.h"
#include "Vendor.h"
#include "MarketDate.h"


class DataRepository;

class WaitlistControl {
public:
    explicit WaitlistControl(DataRepository* repo);

    bool addToWaitlist(Vendor* vendor, MarketDate* marketDate);
    int  optOutOfWaitlist(Vendor* vendor, MarketDate* marketDate);

    // 1-based position, -1 if not in waitlist
    int  getPosition(Vendor* vendor, MarketDate* marketDate);

    // for dashboards/admin screens if needed
    QList<WaitlistEntry> getWaitlistForDate(const QString& marketDate, VendorCategory category) const;
    QList<WaitlistEntry> getWaitlistForVendor(const QString& vendorUsername) const;

private:
    DataRepository* repo;

    static void sortByJoinTime(QList<WaitlistEntry>& entries);
};

#endif