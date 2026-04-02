#include "../../headers/model/SystemAdministrator.h"

SystemAdministrator::SystemAdministrator(const QString& name,
                                         const QString& username,
                                         const QString& phone,
                                         const QString& email)
    : User(name, username, phone, email, UserRole::SystemAdministrator) {
}