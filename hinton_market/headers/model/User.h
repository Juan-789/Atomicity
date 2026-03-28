#ifndef USER_H
#define USER_H

#include <QString>

enum class UserRole {
    Vendor,
    MarketOperator,
    SystemAdministrator
};

class User {
public:
    User(const QString& name,
         const QString& username,
         const QString& phone,
         const QString& email,
         UserRole role);

    virtual ~User();

    QString getName() const;
    QString getUsername() const;
    QString getPhone() const;
    QString getEmail() const;
    UserRole getRole() const;

protected:
    QString name;
    QString username;
    QString phone;
    QString email;
    UserRole role;
};

#endif