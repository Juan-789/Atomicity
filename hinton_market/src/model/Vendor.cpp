#include "../../headers/model/Vendor.h"

Vendor::Vendor(const QString& name,
               const QString& username,
               const QString& phone,
               const QString& email,
               const QString& businessName,
               const QString& mailingAddress,
               VendorCategory category,
               ComplianceDocument* compliance)
    : User(name, username, phone, email, UserRole::Vendor),
      businessName(businessName),
      mailingAddress(mailingAddress),
      category(category),
      compliance(compliance) {
}

QString Vendor::getBusinessName() const {
    return businessName;
}

QString Vendor::getMailingAddress() const {
    return mailingAddress;
}

VendorCategory Vendor::getCategory() const {
    return category;
}

ComplianceDocument* Vendor::getCompliance() const {
    return compliance;
}

bool Vendor::isComplianceGood() {
    return !getCompliance()->isExpired();
}


void Vendor::addNotification(Notification* notification) {
    notifications.append(notification);
}

QList<Notification*> Vendor::getNotifications() {
    return notifications;
}
