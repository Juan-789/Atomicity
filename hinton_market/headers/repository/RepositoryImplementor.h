#ifndef REPOSITORYIMPLEMENTOR_H
#define REPOSITORYIMPLEMENTOR_H

#include <QList>
#include <QString>

#include "../model/User.h"
#include "../model/WaitlistEntry.h"
#include "../model/Notification.h"


class RepositoryImplementor {
public:
    virtual ~RepositoryImplementor() = default;

    // --- session control functions ---
    virtual User* findVendorByNameOrUsername(const QString& text) const = 0;

    // --- BookStall Control functions ---

    // --- Waitlist Control operations ---
    virtual bool waitlistEntryExists(const QString& vendorUsername,
                                    const QString& marketDate,
                                    VendorCategory category) const = 0;
    virtual bool waitlistEntryExistsForDate(const QString& vendorUsername,
                                            const QString& marketDate) const = 0;

    virtual bool insertWaitlistEntry(const WaitlistEntry& entry) = 0;

    virtual bool deleteWaitlistEntry(const QString& vendorUsername,
                                    const QString& marketDate,
                                    VendorCategory category) = 0;

    virtual QList<WaitlistEntry> getWaitlistEntriesForDate(const QString& marketDate) const = 0;

    virtual QList<WaitlistEntry> getWaitlistEntriesForDateAndCategory(const QString& marketDate,
                                                                      VendorCategory category) const = 0;

    virtual QList<WaitlistEntry> getWaitlistEntriesForVendor(const QString& vendorUsername) const = 0;


    // --- Notification ---
    virtual bool addNotification(const Notification& notification) = 0;

    virtual QList<Notification> getNotifications(const QString& vendorUsername) const = 0;
    virtual QList<Notification> getGlobalNotifications() const = 0;
};

#endif