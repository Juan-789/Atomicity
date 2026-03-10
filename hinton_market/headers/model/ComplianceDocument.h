#ifndef COMPLIANCEDOCUMENT_H
#define COMPLIANCEDOCUMENT_H

#include <QString>
#include <QDate>

class ComplianceDocument {

public:
    ComplianceDocument(const QString& type,
                       const QString& documentNumber,
                       const QString& details,
                       const QDate& expiryDate);

    QString getType() const;
    QString getDocumentNumber() const;
    QString getDetails() const;
    QDate getExpiryDate() const;

    bool isExpired() const;

private:
    QString type;
    QString documentNumber;
    QString details;
    QDate expiryDate;
};

#endif
