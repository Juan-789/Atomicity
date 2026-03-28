#ifndef VENDOR_H
#define VENDOR_H

#include "User.h"
#include "VendorCategory.h"
#include "Notification.h"
#include <QString>
#include <QList>
#include "ComplianceDocument.h"

class Vendor : public User {
public:
    Vendor(const QString& name,
           const QString& username,
           const QString& phone,
           const QString& email,
           const QString& businessName,
           const QString& mailingAddress,
           VendorCategory category,
           ComplianceDocument* compliance = nullptr);

    QString getBusinessName() const;
    QString getMailingAddress() const;
    VendorCategory getCategory() const;
    ComplianceDocument* getCompliance() const;
    bool isComplianceGood();
    
    [[deprecated("Use DataRepository::addNotification/getNotifications instead")]]
    void addNotification(Notification* notification);

    [[deprecated("Use DataRepository::getNotifications instead")]]
    QList<Notification*> getNotifications();


private:
    QString businessName;                       // Business name
    QString mailingAddress;                     // Mailing/business address
    VendorCategory category;                    // Food or Artisan
    ComplianceDocument* compliance;        // Related compliance record
    QList<Notification*> notifications;         // Notification
};

#endif
