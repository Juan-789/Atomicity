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

    vendors.append(new Vendor("Raphael Onana", "rapha-pro", "555-1001", "raphael@market.com",
                              "Raphael Fresh Foods", "12 Maple Street", VendorCategory::Food));

    vendors.append(new Vendor("Izuchukwu Amadi", "izuamadi", "555-1002", "izuchukwu@market.com",
                              "Izuchukwu Farm Kitchen", "45 Oak Avenue", VendorCategory::Food));

    vendors.append(new Vendor("Cynthia Brown", "cynthiab", "555-1003", "cynthia@market.com",
                              "Cynthia Organics", "78 Pine Road", VendorCategory::Food));

    vendors.append(new Vendor("Daniel Green", "danielg", "555-1004", "daniel@market.com",
                              "Green Harvest", "30 Cedar Lane", VendorCategory::Food));

    vendors.append(new Vendor("Fargol Azimi", "fargolazi", "555-2001", "fargol@market.com",
                              "Fargol Artisan Crafts", "14 Birch Street", VendorCategory::Artisan));

    vendors.append(new Vendor("Juan Marulanda", "juanm", "555-2002", "juan@market.com",
                              "Juan Handmade Goods", "90 Willow Drive", VendorCategory::Artisan));

    vendors.append(new Vendor("Grace Lee", "gracel", "555-2003", "grace@market.com",
                              "Grace Studio Works", "22 Spruce Court", VendorCategory::Artisan));

    vendors.append(new Vendor("Henry Walker", "henryw", "555-2004", "henry@market.com",
                              "Walker Woodcraft", "61 Elm Street", VendorCategory::Artisan));
}