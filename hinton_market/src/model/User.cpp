#include "../../headers/model/User.h"

User::User(const QString& name,
           const QString& username,
           const QString& phone,
           const QString& email,
           UserRole role)
    : name(name), username(username), phone(phone), email(email), role(role) {
}

User::~User() {
}

QString User::getName() const {
    return name;
}

QString User::getUsername() const {
    return username;
}

QString User::getPhone() const {
    return phone;
}

QString User::getEmail() const {
    return email;
}

UserRole User::getRole() const {
    return role;
}