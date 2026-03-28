#ifndef REPOSITORYIMPLEMENTOR_H
#define REPOSITORYIMPLEMENTOR_H

#include "../model/Vendor.h"
#include "../model/WaitlistEntry.h"
#include <QList>
#include <QString>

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

    virtual bool insertWaitlistEntry(const WaitlistEntry& entry) = 0;

    virtual bool deleteWaitlistEntry(const QString& vendorUsername,
                                    const QString& marketDate,
                                    VendorCategory category) = 0;

    virtual QList<WaitlistEntry> getWaitlistEntriesForDate(const QString& marketDate) const = 0;

    virtual QList<WaitlistEntry> getWaitlistEntriesForDateAndCategory(const QString& marketDate,
                                                                      VendorCategory category) const = 0;

    virtual QList<WaitlistEntry> getWaitlistEntriesForVendor(const QString& vendorUsername) const = 0;


    // --- Notification ---
    virtual bool addNotification(const QString& vendorUsername,
                                const QString& message,
                                NotificationCategory category,
                                const QDateTime& createdAt) = 0;

    virtual QList<Notification> getNotifications(const QString& vendorUsername) const = 0;
};

#endif