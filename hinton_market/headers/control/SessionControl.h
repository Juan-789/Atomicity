#ifndef SESSIONCONTROL_H
#define SESSIONCONTROL_H

#include <QString>
#include "../repository/DataRepository.h"
#include "../model/User.h"
#include "../model/Vendor.h"

class SessionControl {
public:
    SessionControl(DataRepository* dataRepository);

    bool login(const QString& enteredText);
    void logout();

    User* getCurrentUser() const;
    Vendor* getCurrentVendor() const;
    bool isLoggedIn() const;
    QString getCurrentUserName() const;
    DataRepository* getDataRepository() const;

private:
    DataRepository* dataRepository;
    User* currentUser;
};

#endif