#ifndef DATAREPOSITORY_H
#define DATAREPOSITORY_H

#include <QString>

#include "RepositoryImplementor.h"
#include "../model/Vendor.h"
#include "../model/MarketSchedule.h"
#include "../control/WaitlistControl.h"
#include "../control/BookingControl.h"

class DataRepository {
public:
    DataRepository(RepositoryImplementor* implementor);
    ~DataRepository();

    User* findUserByNameOrUsername(const QString& text) const;
    QList<Vendor*> getVendors() const;

    // MarketSchedule
    MarketSchedule* getSchedule() const;
    MarketDate* getMarketDate(const QString& date) const;

    // --- waitlist operations ---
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
    QList<Notification> getNotificationsForVendorFromSender(const QString& vendorUsername,
                                                            const QString& senderUsername) const;
    QList<Notification> getGlobalNotifications() const;
    bool sendNotificationsToMultiple(const QList<QString>& vendorUsernames,
                                     const QString& message,
                                     NotificationCategory category,
                                     const QString& senderUsername = "");

    // --- Booking ---
    BookingControl* getBookingControl() const;

    int getFoodSpotsAvailable(MarketDate&) const;
    int getArtisanSpotsAvailable(MarketDate&) const;

    bool isStallSpotsAvailable(VendorCategory category, MarketDate&);
    bool isVendorBooked(VendorCategory category, const QString& vendorName, MarketDate& date);
    Stall* getVendorStall(VendorCategory category, const QString& vendorName, MarketDate& date);

    const QList<Stall*>& getFoodStalls(MarketDate&) const;
    const QList<Stall*>& getArtisanStalls(MarketDate&) const;

    bool addFoodStall(Stall* stall, MarketDate&);
    bool addArtisanStall(Stall* stall, MarketDate&);

    bool removeFoodStall(Stall* stall, MarketDate&);
    bool removeArtisanStall(Stall* stall, MarketDate&);

private:
    RepositoryImplementor* implementor;
    MarketSchedule* schedule;
};

#endif