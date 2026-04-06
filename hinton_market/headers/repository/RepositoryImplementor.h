#ifndef REPOSITORYIMPLEMENTOR_H
#define REPOSITORYIMPLEMENTOR_H

#include <QList>
#include <QString>

#include "../model/Vendor.h"
#include "../model/MarketDate.h"
#include "../model/WaitlistEntry.h"
#include "../model/Notification.h"
#include "../model/Stall.h"


class RepositoryImplementor {
public:
    virtual ~RepositoryImplementor() = default;

    // --- session control functions ---
    virtual User* findUserByNameOrUsername(const QString& text) const = 0;
    virtual QList<User*> getUsers() const = 0;

    // --- MarketSchedule ---
    virtual QList<MarketDate*> getMarketDates() const = 0;
    virtual MarketDate* findMarketDate(const QString& date) const = 0;

    // --- Waitlist Control ---
    virtual bool waitlistEntryExists(const QString& vendorUsername,
                                     const QString& marketDate,
                                     VendorCategory category) const = 0;

    virtual bool waitlistEntryExistsForDate(const QString& vendorUsername,
                                            const QString& marketDate) const = 0;

    virtual bool insertWaitlistEntry(const WaitlistEntry& entry) = 0;
    virtual bool deleteWaitlistEntry(const QString& vendorUsername,
                                     const QString& date,
                                     VendorCategory category) = 0;

    virtual QList<WaitlistEntry> getWaitlistEntriesForDate(const QString& marketDate) const = 0;
    virtual QList<WaitlistEntry> getWaitlistEntriesForDateAndCategory(const QString& marketDate,
                                                                      VendorCategory category) const = 0;
    virtual QList<WaitlistEntry> getWaitlistEntriesForVendor(const QString& vendorUsername) const = 0;

    // --- Notification ---
    virtual bool addNotification(const Notification& notification) = 0;
    virtual QList<Notification> getNotifications(const QString& vendorUsername) const = 0;
    virtual QList<Notification> getNotificationsForVendorFromSender(const QString& vendorUsername,
                                                                    const QString& senderUsername) const = 0;
    virtual QList<Notification> getGlobalNotifications() const = 0;
    virtual bool sendNotificationsToMultiple(const QList<QString>& vendorUsernames,
                                             const QString& message,
                                             NotificationCategory category = NotificationCategory::System,
                                             const QString& senderUsername = "") = 0;

    // --- BookStall Control ---
    virtual int getFoodSpotsAvailable(MarketDate&) const = 0;
    virtual int getArtisanSpotsAvailable(MarketDate&) const = 0;
    virtual QList<Stall*> getFoodStalls(MarketDate&) = 0;
    virtual QList<Stall*> getArtisanStalls(MarketDate&) = 0;
    
    virtual bool isStallSpotsAvailable(VendorCategory category, MarketDate&) = 0;
    virtual bool isVendorBooked(VendorCategory category, const QString& vendorName, MarketDate& date) = 0;
    virtual Stall* getVendorStall(VendorCategory category, const QString& vendorName, MarketDate& date) = 0;
    virtual bool addArtisanStall(Stall* stall, MarketDate&) = 0;
    virtual bool addFoodStall(Stall* stall, MarketDate&) = 0;

    virtual bool removeFoodStall(Stall* stall, MarketDate&) = 0;
    virtual bool removeArtisanStall(Stall* stall, MarketDate&) = 0;
};

#endif