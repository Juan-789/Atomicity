#include "../../headers/repository/InMemoryRepositoryImplementor.h"

InMemoryRepositoryImplementor::InMemoryRepositoryImplementor() {
    loadDefaultUsers();
}

InMemoryRepositoryImplementor::~InMemoryRepositoryImplementor() {
    for (User* user : users) {
        delete user;
    }
}

User* InMemoryRepositoryImplementor::findUserByNameOrUsername(const QString& text) const {
    QString cleanedText = text.trimmed();

    for (User* user : users) {
        if (user->getName().compare(cleanedText, Qt::CaseInsensitive) == 0 ||
            user->getUsername().compare(cleanedText, Qt::CaseInsensitive) == 0) {
            return user;
        }
    }

    return nullptr;
}

void InMemoryRepositoryImplementor::loadDefaultUsers() {
    if (!users.isEmpty()) {
        return;
    }

    users.append(new Vendor("Raphael Onana", "rapha-pro", "555-1001", "raphael@market.com",
                            "Raphael Fresh Foods", "12 Maple Street", VendorCategory::Food,
                            new ComplianceDocument(VendorCategory::Food, "EF774637", "City of Hintonville Business Licence", "2027-04-15")));

    users.append(new Vendor("Izuchukwu Amadi", "izuamadi", "555-1002", "izuchukwu@market.com",
                            "Izuchukwu Farm Kitchen", "45 Oak Avenue", VendorCategory::Food,
                            new ComplianceDocument(VendorCategory::Food, "EF776346", "City of Hintonville Business Licence", "2027-04-15")));

    users.append(new Vendor("Cynthia Brown", "cynthiab", "555-1003", "cynthia@market.com",
                            "Cynthia Organics", "78 Pine Road", VendorCategory::Food,
                            new ComplianceDocument(VendorCategory::Food, "EF774333", "City of Hintonville Business Licence", "2023-04-15")));

    users.append(new Vendor("Daniel Green", "danielg", "555-1004", "daniel@market.com",
                            "Green Harvest", "30 Cedar Lane", VendorCategory::Food,
                            new ComplianceDocument(VendorCategory::Food, "EF772226", "City of Hintonville Business Licence", "2027-04-15")));

    users.append(new Vendor("Fargol Azimi", "fargolazi", "555-2001", "fargol@market.com",
                            "Fargol Artisan Crafts", "14 Birch Street", VendorCategory::Artisan,
                            new ComplianceDocument(VendorCategory::Artisan, "EF7762343", "City of Hintonville Business Licence", "2026-04-15")));

    users.append(new Vendor("Juan Marulanda", "juanm", "555-2002", "juan@market.com",
                            "Juan Handmade Goods", "90 Willow Drive", VendorCategory::Artisan,
                            new ComplianceDocument(VendorCategory::Artisan, "EF734333", "City of Hintonville Business Licence", "2027-04-15")));

    users.append(new Vendor("Grace Lee", "gracel", "555-2003", "grace@market.com",
                            "Grace Studio Works", "22 Spruce Court", VendorCategory::Artisan,
                            new ComplianceDocument(VendorCategory::Artisan, "EF734332", "City of Hintonville Business Licence", "2022-03-15")));

    users.append(new Vendor("Henry Walker", "henryw", "555-2004", "henry@market.com",
                              "Walker Woodcraft", "61 Elm Street", VendorCategory::Artisan,
                              new ComplianceDocument(VendorCategory::Artisan, "EF776111", "City of Hintonville Business Licence","2021-03-15")));
}





const QList<Stall*>& InMemoryRepositoryImplementor::getFoodStalls(MarketDate& marketDate) const {
    auto iterator = bookingPerDateFood.constFind(marketDate.getDate());
    
    if (iterator != bookingPerDateFood.constEnd()) {
        return iterator.value(); 
    }
    
    static const QList<Stall*> emptyList;
    return emptyList;

}
const QList<Stall*>& InMemoryRepositoryImplementor::getArtisanStalls(MarketDate& marketDate) const {
    auto iterator = bookingPerDateArtisan.constFind(marketDate.getDate());
    
    if (iterator != bookingPerDateArtisan.constEnd()) {
        return iterator.value();
    }
    
    static const QList<Stall*> emptyList;
    return emptyList;
}
int InMemoryRepositoryImplementor::getFoodSpotsAvailable(MarketDate& marketDate) const {
    QList<Stall*> foodStalls = bookingPerDateFood.value(marketDate.getDate()); //change
    return num_foodStalls - foodStalls.size();
}
int InMemoryRepositoryImplementor::getArtisanSpotsAvailable(MarketDate& marketDate) const {
    QList<Stall*> artisanStalls = bookingPerDateArtisan.value(marketDate.getDate());   //change
    return num_artisanStalls - artisanStalls.size();
}
bool InMemoryRepositoryImplementor::isStallSpotsAvailable(VendorCategory category, MarketDate &marketDate) {
    if (category==VendorCategory::Artisan){
        return  getArtisanSpotsAvailable(marketDate) > 0;
    } else if (category==VendorCategory::Food) {
        return  getFoodSpotsAvailable(marketDate) > 0;
    } 
    return false;
}
bool InMemoryRepositoryImplementor::isVendorBooked(VendorCategory category, const QString& vendorName, MarketDate& marketDate) {
    if (category==VendorCategory::Artisan){
        for (Stall* stall : getArtisanStalls(marketDate)) {
            if (!stall) continue;
            if (stall->getVendor() == vendorName) {
                return true;
            }
        }
    } else if (category==VendorCategory::Food) {
        for (Stall* stall : getFoodStalls(marketDate)) {
            if (!stall) return false;
            if (stall->getVendor() == vendorName) {
                return true;
            }
        }
    } 
    return false;
}
Stall* InMemoryRepositoryImplementor::getVendorStall(VendorCategory category, const QString& vendorName, MarketDate& marketDate) {//slow could be faster on storing the vendor and checking if the date there
    if (category==VendorCategory::Artisan) {
        for (Stall* stall : getArtisanStalls(marketDate)) {
            if (stall->getVendor() == vendorName) {
                return stall;
            }
        }
    } else if (category == VendorCategory::Food) {
        for (Stall* stall : getFoodStalls(marketDate)) {
            if (stall->getVendor() == vendorName) {
                return stall;
            }
        }
    }
    return nullptr;
}

bool InMemoryRepositoryImplementor::addFoodStall(Stall* stall, MarketDate& marketDate) {
    if (getFoodSpotsAvailable(marketDate)>0) {
        bookingPerDateFood[marketDate.getDate()].append(stall);
        return true;
    }
    return false;
}
bool InMemoryRepositoryImplementor::addArtisanStall(Stall* stall, MarketDate& marketDate) {
    if (getArtisanSpotsAvailable(marketDate)>0) {
        bookingPerDateArtisan[marketDate.getDate()].append(stall);
        return true;
    }
    return false;
}

bool InMemoryRepositoryImplementor::removeFoodStall(Stall* stall, MarketDate& marketDate) {
    if (!stall) return false;
    if (isVendorBooked(stall->getCategory(), stall->getVendor(), marketDate)) {
        //remove vendor
        bool isRemoved = bookingPerDateFood[marketDate.getDate()].removeOne(stall);
        if (isRemoved) {
            delete stall;
        }
        return true;
    }
    return false;
}
bool InMemoryRepositoryImplementor::removeArtisanStall(Stall* stall, MarketDate& marketDate) {
    if (!stall) return false;
    if (isVendorBooked(stall->getCategory(), stall->getVendor(), marketDate)) {
        //remove vendor
        bool isRemoved = bookingPerDateArtisan[marketDate.getDate()].removeOne(stall);
        if (isRemoved) {
            delete stall;
        }
        return true;
    }
    return false;
}

bool InMemoryRepositoryImplementor::waitlistEntryExists(const QString&, const QString&, VendorCategory) const {
    return false; // TODO: Implement logic later
}
void InMemoryRepositoryImplementor::loadDefaultUsers() {
    if (!users.isEmpty()) {
        return;
    }

    users.append(new Vendor("Raphael Onana", "rapha-pro", "555-1001", "raphael@market.com",
                            "Raphael Fresh Foods", "12 Maple Street", VendorCategory::Food,
                            new ComplianceDocument(VendorCategory::Food, "EF774637", "City of Hintonville Business Licence", "2027-04-15")));

    users.append(new Vendor("Izuchukwu Amadi", "izuamadi", "555-1002", "izuchukwu@market.com",
                            "Izuchukwu Farm Kitchen", "45 Oak Avenue", VendorCategory::Food,
                            new ComplianceDocument(VendorCategory::Food, "EF776346", "City of Hintonville Business Licence", "2027-04-15")));

    users.append(new Vendor("Cynthia Brown", "cynthiab", "555-1003", "cynthia@market.com",
                            "Cynthia Organics", "78 Pine Road", VendorCategory::Food,
                            new ComplianceDocument(VendorCategory::Food, "EF774333", "City of Hintonville Business Licence", "2027-04-15")));

    users.append(new Vendor("Daniel Green", "danielg", "555-1004", "daniel@market.com",
                            "Green Harvest", "30 Cedar Lane", VendorCategory::Food,
                            new ComplianceDocument(VendorCategory::Food, "EF772226", "City of Hintonville Business Licence", "2027-04-15")));

    users.append(new Vendor("Fargol Azimi", "fargolazi", "555-2001", "fargol@market.com",
                            "Fargol Artisan Crafts", "14 Birch Street", VendorCategory::Artisan,
                            new ComplianceDocument(VendorCategory::Artisan, "EF7762343", "City of Hintonville Business Licence", "2027-04-15")));

    users.append(new Vendor("Juan Marulanda", "juanm", "555-2002", "juan@market.com",
                            "Juan Handmade Goods", "90 Willow Drive", VendorCategory::Artisan,
                            new ComplianceDocument(VendorCategory::Artisan, "EF734333", "City of Hintonville Business Licence", "2027-04-15")));
}
bool InMemoryRepositoryImplementor::insertWaitlistEntry(const WaitlistEntry&) {
    return false; // TODO: Implement logic later
}

bool InMemoryRepositoryImplementor::deleteWaitlistEntry(const QString&, const QString&, VendorCategory) {
    return false; // TODO: Implement logic later
}

QList<WaitlistEntry> InMemoryRepositoryImplementor::getWaitlistEntriesForDate(const QString&, VendorCategory) const {
    return QList<WaitlistEntry>(); // TODO: Implement logic later
}

QList<WaitlistEntry> InMemoryRepositoryImplementor::getWaitlistEntriesForVendor(const QString&) const {
    return QList<WaitlistEntry>(); // TODO: Implement logic later
    // users.append(new Vendor("Henry Walker", "henryw", "555-2004", "henry@market.com",
    //                         "Walker Woodcraft", "61 Elm Street", VendorCategory::Artisan,
    //                         new ComplianceDocument(VendorCategory::Artisan, "EF776111", "City of Hintonville Business Licence", "2021-03-15")));

    // users.append(new MarketOperator("Market Operator", "marketop", "555-3001", "operator@market.com"));
    // users.append(new SystemAdministrator("System Administrator", "sysadmin", "555-4001", "admin@market.com"));
}