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

    bool insertWaitlistEntry(const WaitlistEntry& entry);

    bool deleteWaitlistEntry(const QString& vendorUsername,
                             const QString& marketDate,
                             VendorCategory category);

    QList<WaitlistEntry> getWaitlistEntriesForDate(const QString& marketDate) const = 0;

    QList<WaitlistEntry> getWaitlistEntriesForDateAndCategory(const QString& marketDate,
                                                                      VendorCategory category) const = 0;

    QList<WaitlistEntry> getWaitlistEntriesForVendor(const QString& vendorUsername) const;

    // --- Notification ---
    bool addNotification(const QString& vendorUsername,
                                const QString& message,
                                NotificationCategory category,
                                const QDateTime& createdAt) = 0;

    QList<Notification> getNotifications(const QString& vendorUsername) const = 0;

private:
    void initializeMarketSchedule();

    RepositoryImplementor* implementor;
    MarketSchedule* schedule;
    WaitlistControl* waitlistControl;
};

#endif