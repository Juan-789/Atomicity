#include "./headers/model/WaitlistEntry.h"


WaitlistEntry::WaitlistEntry()
    : vendorUsername("")
    , marketDate("")
    , category(VendorCategory::Food) // just default to food
    , joinedAt(QDateTime())
{}

WaitlistEntry::WaitlistEntry(const QString& vendorUsername,
                             const QString& marketDate,
                             VendorCategory category,
                             const QDateTime& joinedAt)
    : vendorUsername(vendorUsername)
    , marketDate(marketDate)
    , category(category)
    , joinedAt(joinedAt)
{}

const QString& WaitlistEntry::getVendorUsername() const {
    return vendorUsername;
}

const QString& WaitlistEntry::getMarketDate() const {
    return marketDate;
}

VendorCategory WaitlistEntry::getCategory() const {
    return category;
}

const QDateTime& WaitlistEntry::getJoinedAt() const {
    return joinedAt;
}

bool WaitlistEntry::matches(const QString& username,
                            const QString& date,
                            VendorCategory cat) const
{
    return vendorUsername == username
        && marketDate == date
        && category == cat;
}