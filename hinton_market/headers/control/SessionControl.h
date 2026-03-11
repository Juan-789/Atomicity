#ifndef SESSIONCONTROL_H
#define SESSIONCONTROL_H

#include <QString>
#include "../repository/DataRepository.h"
#include "../model/Vendor.h"

class SessionControl {
public:
    SessionControl(DataRepository* dataRepository);

    bool login(const QString& enteredText);
    void logout();

    Vendor* getCurrentVendor() const;
    bool isLoggedIn() const;
    QString getCurrentVendorName() const;
    DataRepository* getDataRepository() const;

private:
    DataRepository* dataRepository;
    Vendor* currentVendor;
};

#endif
