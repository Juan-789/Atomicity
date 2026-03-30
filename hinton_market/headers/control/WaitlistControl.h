#ifndef WAITLISTCONTROL_H
#define WAITLISTCONTROL_H

#include "headers/model/Vendor.h"
#include "headers/model/MarketDate.h"
#include "headers/model/Notification.h"
#include "headers/model/WaitlistEntry.h"

#include <QList>

class DataRepository;

class WaitlistControl {
public:
    explicit WaitlistControl(DataRepository* repo);

    bool addToWaitlist(Vendor* vendor, MarketDate* marketDate);
    int  optOutOfWaitlist(Vendor* vendor, MarketDate* marketDate);

    // 1-based position, -1 if not in waitlist
    int  getPosition(Vendor* vendor, MarketDate* marketDate);

    // organizer/admin use cases
    QList<WaitlistEntry> getWaitlistEntriesForDate(const QString& marketDate) const;
    QList<WaitlistEntry> getWaitlistEntriesForDateAndCategory(const QString& marketDate,
                                                              VendorCategory category) const;

    QList<WaitlistEntry> getWaitlistEntriesForVendor(const QString& vendorUsername) const;

private:
    DataRepository* repo;

    static void sortByJoinTime(QList<WaitlistEntry>& entries);
};

#endif
