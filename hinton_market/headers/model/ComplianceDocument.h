#ifndef COMPLIANCEDOCUMENT_H
#define COMPLIANCEDOCUMENT_H

#include "VendorCategory.h"
#include <QString>
#include <QDate>

class ComplianceDocument {

public:
    ComplianceDocument(VendorCategory complianceType,
                       const QString& documentNumber,
                       const QString& details,
                       const QString expiryDate);

    QString getType() const;
    QString getDocumentNumber() const;
    QString getDetails() const;
    QString getExpiryDate() const;

    bool isExpired() const;

    QString categoryToString() const {
        switch (complianceType) {
            case VendorCategory::Food:   return "Food";
            case VendorCategory::Artisan: return "Artisan";
            default:                             return "NA";
        }
    }

private:
    VendorCategory complianceType;
    QString documentNumber;
    QString details;
    QString expiryDate;
};

#endif
