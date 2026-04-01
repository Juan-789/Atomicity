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
    bool sendNotificationsToMultiple(const QList<QString>& vendorUsernames, const QString& message, NotificationCategory category);
    
    // --- Booking ---
    BookingControl* getBookingControl() const;
    
    int getFoodSpotsAvailable(MarketDate&) const;
    int getArtisanSpotsAvailable(MarketDate&) const;
    
    bool isStallSpotsAvailable(VendorCategory category, MarketDate&); //const maybe??
    bool isVendorBooked(VendorCategory category, const QString& vendorName, MarketDate& date); //slow could be faster on storing the vendor and checking if the date there
    Stall* getVendorStall(VendorCategory category, const QString& vendorName, MarketDate& date); //slow could be faster on storing the vendor and checking if the date there

    const QList<Stall*>& getFoodStalls(MarketDate&) const;
    const QList<Stall*>& getArtisanStalls(MarketDate&) const;

    bool addFoodStall(Stall* stall, MarketDate&);
    bool addArtisanStall(Stall* stall, MarketDate&);

    bool removeFoodStall(Stall* stall, MarketDate&);
    bool removeArtisanStall(Stall* stall, MarketDate&);

private:
    void initializeMarketSchedule();

    RepositoryImplementor* implementor;
    MarketSchedule* schedule;
};

#endif
