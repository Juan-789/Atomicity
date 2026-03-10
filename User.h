#ifndef USER_H
#define USER_H

#include <QString>

class User {
public:
    User(const QString& name,
         const QString& username,
         const QString& phone,
         const QString& email);

    virtual ~User();

    QString getName() const;
    QString getUsername() const;
    QString getPhone() const;
    QString getEmail() const;

protected:
    QString name;       // General/display name
    QString username;   // System username
    QString phone;      // Shared contact phone
    QString email;      // Shared contact email
};

#endif