#ifndef REPOSITORYIMPLEMENTOR_H
#define REPOSITORYIMPLEMENTOR_H

#include <QString>
#include "../model/Vendor.h"
#include "../model/MarketDate.h"
#include "../model/WaitlistEntry.h"
#include "../model/User.h"

class RepositoryImplementor {
public:
    virtual ~RepositoryImplementor() = default;

    virtual Vendor* findVendorByNameOrUsername(const QString& text) const = 0;
    virtual bool waitlistEntryExists(const QString& vendorUsername, const QString& date, VendorCategory category) const = 0;
    virtual bool insertWaitlistEntry(const WaitlistEntry& entry) = 0;
    virtual bool deleteWaitlistEntry(const QString& vendorUsername, const QString& date, VendorCategory category) = 0;
    virtual QList<WaitlistEntry> getWaitlistEntriesForDate(const QString& marketDate, VendorCategory category) const = 0;
    virtual QList<WaitlistEntry> getWaitlistEntriesForVendor(const QString& vendorUsername) const = 0;
    
    virtual int getFoodSpotsAvailable(MarketDate&) const = 0;
    virtual int getArtisanSpotsAvailable(MarketDate&) const = 0;
    
    virtual bool isStallSpotsAvailable(VendorCategory category, MarketDate&) = 0; //const maybe??
    virtual bool isVendorBooked(VendorCategory category, const QString& vendorName, MarketDate& date) = 0; //slow could be faster on storing the vendor and checking if the date there
    virtual Stall* getVendorStall(VendorCategory category, const QString& vendorName, MarketDate& date) = 0; //slow could be faster on storing the vendor and checking if the date there

    virtual const QList<Stall*>& getFoodStalls(MarketDate&) const = 0;
    virtual const QList<Stall*>& getArtisanStalls(MarketDate&) const = 0;

    virtual bool addFoodStall(Stall* stall, MarketDate&) = 0;
    virtual bool addArtisanStall(Stall* stall, MarketDate&) = 0;

    virtual bool removeFoodStall(Stall* stall, MarketDate&) = 0;
    virtual bool removeArtisanStall(Stall* stall, MarketDate&) = 0;

    virtual User* findUserByNameOrUsername(const QString& text) const = 0;
};

#endif