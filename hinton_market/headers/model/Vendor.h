#ifndef VENDOR_H
#define VENDOR_H

#include <QString>

class Vendor {

public:
    Vendor(const QString& username, const QString& businessName, const QString& category);

    QString getUsername() const;
    QString getBusinessName() const;
    QString getCategory() const;

private:
    QString username;
    QString businessName;
    QString category;
};

#endif
