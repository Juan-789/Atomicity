#include "./headers/model/Vendor.h"

Vendor::Vendor(const QString& username, const QString& businessName, const QString& category)
    : username(username), businessName(businessName), category(category)
{}

QString Vendor::getUsername() const {
    return username;
}

QString Vendor::getBusinessName() const {
    return businessName;
}

QString Vendor::getCategory() const {
    return category;
}
