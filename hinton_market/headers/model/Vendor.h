#ifndef VENDOR_H
#define VENDOR_H

#include <QString>

class vendor {
public:
    vendor(const QString& username, const QString& businessName, const QString& category);

    QString getUsername() const;
    QString getBUsinessName() const;
    QString getCategory() const;

private:
    QString username;
    QString businessName;
    QString category;
};

#endif
