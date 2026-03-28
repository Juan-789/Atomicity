#ifndef INMEMORYREPOSITORYIMPLEMENTOR_H
#define INMEMORYREPOSITORYIMPLEMENTOR_H

#include "RepositoryImplementor.h"
#include "../model/User.h"
#include "../model/Vendor.h"
#include "../model/Stall.h"
#include "../model/MarketDate.h"
#include <QHash>
#include "../model/MarketOperator.h"
#include "../model/SystemAdministrator.h"
#include <QVector>
#include <QList>

class InMemoryRepositoryImplementor : public RepositoryImplementor {
public:
    InMemoryRepositoryImplementor();
    ~InMemoryRepositoryImplementor();
    bool waitlistEntryExists(const QString& vendorUsername, const QString& date, VendorCategory category) const override;
    bool insertWaitlistEntry(const WaitlistEntry& entry) override;
    bool deleteWaitlistEntry(const QString& vendorUsername, const QString& date, VendorCategory category) override;
    QList<WaitlistEntry> getWaitlistEntriesForDate(const QString& marketDate, VendorCategory category) const override;
    QList<WaitlistEntry> getWaitlistEntriesForVendor(const QString& vendorUsername) const override;
    Vendor* findVendorByNameOrUsername(const QString& text) const override;
    int getFoodSpotsAvailable(MarketDate& marketDate) const override;
    int getArtisanSpotsAvailable(MarketDate& marketDate) const override;

    bool isStallSpotsAvailable(VendorCategory category, MarketDate&) override; //const maybe??
    bool isVendorBooked(VendorCategory category, const QString& vendorName, MarketDate& date) override; //slow could be faster on storing the vendor and checking if the date there
    Stall* getVendorStall(VendorCategory category, const QString& vendorName, MarketDate& date) override; //slow could be faster on storing the vendor and checking if the date there

    const QList<Stall*>& getFoodStalls(MarketDate&) const override;
    const QList<Stall*>& getArtisanStalls(MarketDate&) const override;

    bool addFoodStall(Stall* stall, MarketDate&) override;
    bool addArtisanStall(Stall* stall, MarketDate&) override;

    bool removeFoodStall(Stall* stall, MarketDate&) override;
    bool removeArtisanStall(Stall* stall, MarketDate&) override;



private:
    void loadDefaultVendors();
    // rails as to how many can there be
    int num_foodStalls = 2;
    int num_artisanStalls = 2;

    QHash<QString, QList<Stall*>> bookingPerDateArtisan;
    QHash<QString, QList<Stall*>> bookingPerDateFood;

    User* findUserByNameOrUsername(const QString& text) const override;

    void loadDefaultUsers();

    QList<User*> users;
};

#endif