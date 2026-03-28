#ifndef DATAREPOSITORY_H
#define DATAREPOSITORY_H

#include <QString>
#include "RepositoryImplementor.h"
#include "../model/User.h"
#include "../model/Vendor.h"
#include "../model/MarketSchedule.h"
#include "../control/WaitlistControl.h"

class DataRepository {
public:
    DataRepository(RepositoryImplementor* implementor);
    ~DataRepository();

    User* findUserByNameOrUsername(const QString& text) const;

    MarketSchedule* getSchedule() const;
    MarketDate* getMarketDate(const QString& date) const;
    WaitlistControl* getWaitlistControl() const;

    // --- waitlist operations (Bridge Abstraction forwards to implementor) ---
    bool waitlistEntryExists(const QString& vendorUsername,
                             const QString& marketDate,
                             VendorCategory category) const;

    bool waitlistEntryExistsForDate(const QString& vendorUsername,
                                            const QString& marketDate) const;

    bool insertWaitlistEntry(const WaitlistEntry& entry);

    bool deleteWaitlistEntry(const QString& vendorUsername,
                             const QString& marketDate,
                             VendorCategory category);

    QList<WaitlistEntry> getWaitlistEntriesForDate(const QString& marketDate) const;

    QList<WaitlistEntry> getWaitlistEntriesForDateAndCategory(const QString& marketDate,
                                                                      VendorCategory category) const;

    QList<WaitlistEntry> getWaitlistEntriesForVendor(const QString& vendorUsername) const;

    // --- Notification ---
    bool addNotification(const Notification& notification);

    QList<Notification> getNotifications(const QString& vendorUsername) const;
    QList<Notification> getGlobalNotifications() const;

private:
    void initializeMarketSchedule();

    RepositoryImplementor* implementor;
    MarketSchedule* schedule;
    WaitlistControl* waitlistControl;
};

#endif