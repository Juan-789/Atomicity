#ifndef SYSTEMADMINISTRATOR_H
#define SYSTEMADMINISTRATOR_H

#include "User.h"

class SystemAdministrator : public User {
public:
    SystemAdministrator(const QString& name,
                        const QString& username,
                        const QString& phone,
                        const QString& email);
};

#endif