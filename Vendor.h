#ifndef VENDOR_H
#define VENDOR_H

#include "User.h"
#include "VendorCategory.h"
#include <QString>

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
    bool isComplianceGood() const;


private:
    QString businessName;                       // Business name
    QString mailingAddress;                     // Mailing/business address
    VendorCategory category;                    // Food or Artisan
    ComplianceDocumentation* compliance;        // Related compliance record
};

#endif