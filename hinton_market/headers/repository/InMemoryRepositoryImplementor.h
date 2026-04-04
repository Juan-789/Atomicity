#ifndef INMEMORYREPOSITORYIMPLEMENTOR_H
#define INMEMORYREPOSITORYIMPLEMENTOR_H

#include <QHash>
#include <QList>

#include "RepositoryImplementor.h"
#include "../model/User.h"
#include "../model/Vendor.h"
#include "../model/Stall.h"
#include "../model/MarketDate.h"
#include "../model/MarketOperator.h"
#include "../model/SystemAdministrator.h"

class InMemoryRepositoryImplementor : public RepositoryImplementor {
public:
    InMemoryRepositoryImplementor();
    ~InMemoryRepositoryImplementor();

    User* findUserByNameOrUsername(const QString& text) const override;

    // --- Users ---
    QList<User*> getUsers() const override;

    // --- MarketSchedule ---
    QList<MarketDate*> getMarketDates() const override;
    MarketDate* findMarketDate(const QString& date) const override;

    // --- Waitlist ---
    bool waitlistEntryExists(const QString& vendorUsername,
                             const QString& marketDate,
                             VendorCategory category) const override;

    bool waitlistEntryExistsForDate(const QString& vendorUsername,
                                    const QString& marketDate) const override;

    bool insertWaitlistEntry(const WaitlistEntry& entry) override;
    bool deleteWaitlistEntry(const QString& vendorUsername,
                             const QString& date,
                             VendorCategory category) override;

    QList<WaitlistEntry> getWaitlistEntriesForDate(const QString& marketDate) const override;
    QList<WaitlistEntry> getWaitlistEntriesForDateAndCategory(const QString& marketDate,
                                                              VendorCategory category) const override;
    QList<WaitlistEntry> getWaitlistEntriesForVendor(const QString& vendorUsername) const override;

    // --- Notifications ---
    bool addNotification(const Notification& notification) override;
    QList<Notification> getNotifications(const QString& vendorUsername) const override;
    QList<Notification> getNotificationsForVendorFromSender(const QString& vendorUsername,
                                                            const QString& senderUsername) const override;
    QList<Notification> getGlobalNotifications() const override;
    bool sendNotificationsToMultiple(const QList<QString>& vendorUsernames,
                                     const QString& message,
                                     NotificationCategory category,
                                     const QString& senderUsername) override;

    // --- Booking ---
    int getFoodSpotsAvailable(MarketDate& marketDate) const override;
    int getArtisanSpotsAvailable(MarketDate& marketDate) const override;
    bool isStallSpotsAvailable(VendorCategory category, MarketDate&) override;
    bool isVendorBooked(VendorCategory category, const QString& vendorName, MarketDate& date) override;
    Stall* getVendorStall(VendorCategory category, const QString& vendorName, MarketDate& date) override;

    const QList<Stall*>& getFoodStalls(MarketDate&) const override;
    const QList<Stall*>& getArtisanStalls(MarketDate&) const override;

    bool addFoodStall(Stall* stall, MarketDate&) override;
    bool addArtisanStall(Stall* stall, MarketDate&) override;

    bool removeFoodStall(Stall* stall, MarketDate&) override;
    bool removeArtisanStall(Stall* stall, MarketDate&) override;

private:
    void loadDefaultUsers();
    void loadDefaultMarketDates();

private:
    int num_foodStalls = 2;
    int num_artisanStalls = 2;

    QList<User*> users;
    QList<MarketDate*> marketDates;

    QHash<QString, QList<Stall*>> bookingPerDateArtisan;
    QHash<QString, QList<Stall*>> bookingPerDateFood;

    QList<WaitlistEntry> waitlistEntries;
    QList<Notification> notifications;
};

#endif