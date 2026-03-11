#include "./headers/model/ComplianceDocument.h"

ComplianceDocument::ComplianceDocument(const QString& type,
                                       const QString& documentNumber,
                                       const QString& details,
                                       const QDate& expiryDate)
    : type(type),
      documentNumber(documentNumber),
      details(details),
      expiryDate(expiryDate)
{}

QString ComplianceDocument::getType() const {
    return type;
}

QString ComplianceDocument::getDocumentNumber() const {
    return documentNumber;
}

QString ComplianceDocument::getDetails() const {
    return details;
}

QDate ComplianceDocument::getExpiryDate() const {
    return expiryDate;
}

bool ComplianceDocument::isExpired() const {
    return expiryDate < QDate::currentDate();
}
