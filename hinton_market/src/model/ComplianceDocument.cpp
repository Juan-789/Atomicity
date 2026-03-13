#include "./headers/model/ComplianceDocument.h"

ComplianceDocument::ComplianceDocument(VendorCategory complianceType,
                                       const QString& documentNumber,
                                       const QString& details,
                                       const QString expiryDate)
    : complianceType(complianceType),
      documentNumber(documentNumber),
      details(details),
      expiryDate(expiryDate)
{}

QString ComplianceDocument::getType() const {
    return this->categoryToString();
}

QString ComplianceDocument::getDocumentNumber() const {
    return documentNumber;
}

QString ComplianceDocument::getDetails() const {
    return details;
}

QString ComplianceDocument::getExpiryDate() const {
    return expiryDate;
}

bool ComplianceDocument::isExpired() const {
    QDate expiry = QDate::fromString(expiryDate, "yyyy-MM-dd");
    return expiry < QDate::currentDate();
}
