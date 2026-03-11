#include "../../headers/repository/InMemoryRepositoryImplementor.h"

InMemoryRepositoryImplementor::InMemoryRepositoryImplementor() {
    loadDefaultVendors();
}

InMemoryRepositoryImplementor::~InMemoryRepositoryImplementor() {
    for (Vendor* vendor : vendors) {
        delete vendor;
    }
}

Vendor* InMemoryRepositoryImplementor::findVendorByNameOrUsername(const QString& text) const {
    QString cleanedText = text.trimmed();

    for (Vendor* vendor : vendors) {
        if (vendor->getName().compare(cleanedText, Qt::CaseInsensitive) == 0 ||
            vendor->getUsername().compare(cleanedText, Qt::CaseInsensitive) == 0) {
            return vendor;
        }
    }

    return nullptr;
}

void InMemoryRepositoryImplementor::loadDefaultVendors() {
    if (!vendors.isEmpty()) {
        return;
    }

    vendors.append(new Vendor("Alice Johnson", "alicej", "555-1001", "alice@market.com",
                              "Alice Fresh Foods", "12 Maple Street", VendorCategory::Food));

    vendors.append(new Vendor("Brian Smith", "brians", "555-1002", "brian@market.com",
                              "Brian Farm Kitchen", "45 Oak Avenue", VendorCategory::Food));

    vendors.append(new Vendor("Cynthia Brown", "cynthiab", "555-1003", "cynthia@market.com",
                              "Cynthia Organics", "78 Pine Road", VendorCategory::Food));

    vendors.append(new Vendor("Daniel Green", "danielg", "555-1004", "daniel@market.com",
                              "Green Harvest", "30 Cedar Lane", VendorCategory::Food));

    vendors.append(new Vendor("Emma Wilson", "emmaw", "555-2001", "emma@market.com",
                              "Emma Artisan Crafts", "14 Birch Street", VendorCategory::Artisan));

    vendors.append(new Vendor("Frank Thomas", "frankt", "555-2002", "frank@market.com",
                              "Thomas Handmade Goods", "90 Willow Drive", VendorCategory::Artisan));

    vendors.append(new Vendor("Grace Lee", "gracel", "555-2003", "grace@market.com",
                              "Grace Studio Works", "22 Spruce Court", VendorCategory::Artisan));

    vendors.append(new Vendor("Henry Walker", "henryw", "555-2004", "henry@market.com",
                              "Walker Woodcraft", "61 Elm Street", VendorCategory::Artisan));
}