#ifndef SqliteRepositoryImplementor_H
#define SqliteRepositoryImplementor_H

#include "headers/model/User.h"
#include "headers/model/Vendor.h"
#include "headers/model/MarketOperator.h"
#include "headers/model/SystemAdministrator.h"
#include "headers/model/WaitlistEntry.h"
#include "headers/model/Notification.h"
#include "headers/model/ComplianceDocument.h"

#include "RepositoryImplementor.h"
#include <QSqlDatabase>
#include <QString>
#include <QSqlQuery>


class SqliteRepositoryImplementor : public RepositoryImplementor {
public:
    explicit SqliteRepositoryImplementor(const QString& dbPath = "market.db");
    ~SqliteRepositoryImplementor();

    // --- session ---
    User* findUserByNameOrUsername(const QString& text) const override;
    QList<User*> getUsers() const override;

    // --- MarketSchedule ---
    QList<MarketDate*> getMarketDates() const override;
    MarketDate* findMarketDate(const QString& date) const override;

    // --- waitlist ---
    bool waitlistEntryExists(const QString& vendorUsername,
                             const QString& marketDate,
                             VendorCategory category) const override;

    bool waitlistEntryExistsForDate(const QString& vendorUsername,
                                    const QString& marketDate) const override;

    bool insertWaitlistEntry(const WaitlistEntry& entry) override;

    bool deleteWaitlistEntry(const QString& vendorUsername,
                             const QString& marketDate,
                             VendorCategory category) override;

    QList<WaitlistEntry> getWaitlistEntriesForDate(const QString& marketDate) const override;

    QList<WaitlistEntry> getWaitlistEntriesForDateAndCategory(const QString& marketDate,
                                                              VendorCategory category) const override;

    QList<WaitlistEntry> getWaitlistEntriesForVendor(const QString& vendorUsername) const override;

    // --- notifications ---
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
    bool isStallSpotsAvailable(VendorCategory category, MarketDate&) override; //const maybe??
    bool isVendorBooked(VendorCategory category, const QString& vendorName, MarketDate& date) override; //slow could be faster on storing the vendor and checking if the date there
    Stall* getVendorStall(VendorCategory category, const QString& vendorName, MarketDate& date) override;

    QList<Stall*> getFoodStalls(MarketDate&) override;
    QList<Stall*> getArtisanStalls(MarketDate&) override;

    bool addFoodStall(Stall* stall, MarketDate&) override;
    bool addArtisanStall(Stall* stall, MarketDate&) override;

    bool removeFoodStall(Stall* stall, MarketDate&) override;
    bool removeArtisanStall(Stall* stall, MarketDate&) override;

    void initializeDatabase();
    


private:
    QSqlDatabase db;
    bool openDatabase(const QString& dbPath);
    void createTables();

    // Helper methods
    QString categoryToString(VendorCategory cat) const;
    VendorCategory stringToCategory(const QString& str) const;
    
    // Object factories
    Vendor* createVendorFromQuery(const QSqlQuery& query) const;
    User* createUserFromQuery(const QSqlQuery& query) const;
    WaitlistEntry createWaitlistEntryFromQuery(const QSqlQuery& query) const;
    Notification createNotificationFromQuery(const QSqlQuery& query) const;
};

#endif
