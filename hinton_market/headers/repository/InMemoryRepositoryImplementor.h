#ifndef INMEMORYREPOSITORYIMPLEMENTOR_H
#define INMEMORYREPOSITORYIMPLEMENTOR_H

#include "../model/Vendor.h"
#include "RepositoryImplementor.h"
#include "../model/User.h"
#include "../model/MarketOperator.h"
#include "../model/SystemAdministrator.h"
#include <QVector>
#include <QList>

class InMemoryRepositoryImplementor : public RepositoryImplementor {

public:
    InMemoryRepositoryImplementor();
    ~InMemoryRepositoryImplementor();

    User* findUserByNameOrUsername(const QString& text) const override;

    // --- waitlist operations ---
    bool waitlistEntryExists(const QString& vendorUsername,
                             const QString& marketDate,
                             VendorCategory category) const override;

    bool insertWaitlistEntry(const WaitlistEntry& entry) override;

    bool deleteWaitlistEntry(const QString& vendorUsername,
                             const QString& marketDate,
                             VendorCategory category) override;

    QList<WaitlistEntry> getWaitlistEntriesForDate(const QString& marketDate) const override;

    QList<WaitlistEntry> getWaitlistEntriesForDateAndCategory(const QString& marketDate,
                                                                      VendorCategory category) const override;

    QList<WaitlistEntry> getWaitlistEntriesForVendor(const QString& vendorUsername) const override;

    // Notifications
    bool addNotification(const QString& vendorUsername,
                                const QString& message,
                                NotificationCategory category,
                                const QDateTime& createdAt) override;

    QList<Notification> getNotifications(const QString& vendorUsername) const override;


    // --- waitlist operations ---
    bool waitlistEntryExists(const QString& vendorUsername,
                             const QString& marketDate,
                             VendorCategory category) const override;

    bool insertWaitlistEntry(const WaitlistEntry& entry) override;

    bool deleteWaitlistEntry(const QString& vendorUsername,
                             const QString& marketDate,
                             VendorCategory category) override;

    QList<WaitlistEntry> getWaitlistEntriesForDate(const QString& marketDate) const override;

    QList<WaitlistEntry> getWaitlistEntriesForDateAndCategory(const QString& marketDate,
                                                                      VendorCategory category) const override;

    QList<WaitlistEntry> getWaitlistEntriesForVendor(const QString& vendorUsername) const override;

    // Notifications
    bool addNotification(const QString& vendorUsername,
                                const QString& message,
                                NotificationCategory category,
                                const QDateTime& createdAt) override;

    QList<Notification> getNotifications(const QString& vendorUsername) const override;


private:
    void loadDefaultUsers();

    QList<User*> users;

    // This replaces the old 8 waitlists storage. Each entry belongs to a (date, category) waitlist.
    QList<WaitlistEntry> waitlistEntries;
    QList<Notification> notifications;
};

#endif