#ifndef VENDOR_H
#define VENDOR_H

#include "User.h"
#include "VendorCategory.h"
#include "Notification.h"
#include <QString>
#include <QList>

class ComplianceDocumentation;  // Forward declaration


class Vendor : public User {
public:
    Vendor(const QString& name,
           const QString& username,
           const QString& phone,
           const QString& email,
           const QString& businessName,
           const QString& mailingAddress,
           VendorCategory category,
           ComplianceDocumentation* compliance = nullptr);

    QString getBusinessName() const;
    QString getMailingAddress() const;
    VendorCategory getCategory() const;
    ComplianceDocumentation* getCompliance() const;
    bool isComplianceGood();
    void addNotification(Notification* notification);
    QList<Notification*> getNotifications();



private:
    QString businessName;                       // Business name
    QString mailingAddress;                     // Mailing/business address
    VendorCategory category;                    // Food or Artisan
    ComplianceDocumentation* compliance;        // Related compliance record
    QList<Notification*> notifications;         // Notification
};

#endif
