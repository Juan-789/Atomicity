#include "./headers/control/WaitlistControl.h"


WaitlistControl::WaitlistControl() {}

WaitlistControl::~WaitlistControl() {
    qDeleteAll(waitlists);
    waitlists.clear();
}

int WaitlistControl::addToWaitlist(Vendor* vendor, MarketDate* marketDate) {
    if (!repo || !vendor || !marketDate) return 3; //just bad
    if (!vendor->isComplianceGood()) return 2; //expired compliance


    const QString username = vendor->getUsername();
    const QString date     = marketDate->getDate();
    const VendorCategory cat = vendor->getCategory();    
    // only one waitlist per vendor per date (any category)
    QList<WaitlistEntry> vendorEntries = repo->getWaitlistEntriesForVendor(username);
    for (const WaitlistEntry& e : vendorEntries) {
        if (e.getMarketDate()->getDate() == date) {
            return 1;
        }
    }


    // Avoids duplicates for same (username, date, category)
    if (repo->waitlistEntryExists(username, date, cat)) {
        return 1;
    }

    WaitlistEntry entry(username, date, cat);
    if (!repo->insertWaitlistEntry(entry)) {
        return 1;
    }

    // notification (in-memory for now). sent already by marketScheduleView
    // int position = getPosition(vendor, marketDate);
    // repo->addNotification(Notification{
    //     vendor->getUsername(), 
    //     "You joined the waitlist for " + date + " — position " + QString::number(position),
    //     NotificationCategory::System, 
    // });

    return 0;
}
// /**
//  * @brief WaitlistControl::addToWaitlist
//  * Adds a vendor to the waitlist matching their category + requested date.
//  * Enforces two rules:
//  *   1. Vendor can't be on any waitlist (Food or Artisan) for the same date
//  *   2. Target waitlist must exist
//  * @param vendor: vendor requesting to join
//  * @param marketDate: the market date they want to wait for
//  * @return true if successfully added, false if rejected by either rule
//  */
// int WaitlistControl::addToWaitlist(Vendor* vendor, MarketDate* marketDate) {
//     // Rule: one waitlist per vendor per date
//     if (vendorExistsOnDateWaitlist(vendor, marketDate->getDate()))
//         return false;

//     Waitlist* w = findWaitlist(vendor->getCategory(), marketDate->getDate());
//     if (!w) return false;

//     return w->addToWaitlist(vendor, marketDate);
// }

/**
 * @brief WaitlistControl::initializeWaitlists
 * Creates 2 waitlists per market date (Food + Artisan), 8 total at startup.
 * @param dates: list of all 4 active MarketDate pointers
 */
void WaitlistControl::initializeWaitlists(const QList<MarketDate*>& dates) {
    for (MarketDate* date : dates) {
        waitlists.append(new Waitlist(VendorCategory::Food, date));
        waitlists.append(new Waitlist(VendorCategory::Artisan, date));
    }
}


/**
 * @brief WaitlistControl::findWaitlist
 * Private helper. Searches all waitlists for the one matching category & date.
 * @param category: "Food" or "Artisan"
 * @param date: ISO date string "YYYY-MM-DD"
 * @return Waitlist* if found, nullptr otherwise
 */
Waitlist* WaitlistControl::findWaitlist(VendorCategory category, const QString& date) {
    for (Waitlist* w : waitlists) {
        if (w->getCategory() == category && w->getMarketDate()->getDate() == date)
            return w;  //
    }
    return nullptr;
}

/**
 * @brief WaitlistControl::vendorExistsOnDateWaitlist
 * Checks if a vendor is already on ANY waitlist for a given date (Food or Artisan).
 * @param vendor: vendor to check
 * @param date: ISO date string "YYYY-MM-DD"
 * @return Waitlist* the waitlist they're already on, nullptr if not found on any
 */
Waitlist* WaitlistControl::vendorExistsOnDateWaitlist(Vendor* vendor, const QString& date) {
    for (Waitlist* w : waitlists) {
        if (w->getMarketDate()->getDate() == date) {
            if (w->isInWaitlist(vendor->getUsername()) != -1)
                return w;
        }
    }
    return nullptr;
}







/**
 * @brief WaitlistControl::optOutOfWaitlist
 * Removes a vendor from whichever waitlist they're on for a given date.
 * @param vendor: vendor opting out
 * @param marketDate: the market date they want to leave
 * @return
 *    - 0 if successfully removed
 *    - 1 if vendor was not found on any waitlist
 */
int WaitlistControl::optOutOfWaitlist(Vendor* vendor, MarketDate* marketDate) {
    Waitlist* w = findWaitlist(vendor->getCategory(), marketDate->getDate());
    if (!w) return -1;
    return w->optOutOfWaitlist(vendor);
}



/**
 * @brief WaitlistControl::getPosition
 * Returns the vendor's current position in the waitlist for their category + date.
 * @param vendor: vendor to look up
 * @param marketDate: the market date to check
 * @return int position (1-based indexing), or -1 if not in waitlist
 */
int WaitlistControl::getPosition(Vendor* vendor, MarketDate* marketDate) {
    Waitlist* w = vendorExistsOnDateWaitlist(vendor, marketDate->getDate());
    if (!w) return -1;
    return w->isInWaitlist(vendor->getUsername());
}



/**
 * @brief WaitlistControl::getWaitlist
 * Returns the full Waitlist object for a given category + date.
 * Might be used by the dashboard to display the queue.
 * @param category: Food or Artisan
 * @param date: ISO date string
 * @return Waitlist* if found, nullptr otherwise
 */
Waitlist* WaitlistControl::getDateWaitlist(VendorCategory category, const QString& date) {
    return findWaitlist(category, date);
}



/**
 * @brief WaitlistControl::getVendorWaitlists
 * Returns all waitlists a vendor is currently enrolled in.
 * @param vendor: vendor to search for
 * @return QList of Waitlist* the vendor appears in
 */
QList<Waitlist*> WaitlistControl::getVendorWaitlists(Vendor* vendor) {
    QList<Waitlist*> result;

    for (Waitlist* w : this->waitlists) {
        if (w->isInWaitlist(vendor->getUsername()) != -1)
            result.append(w);
    }
    return result;
}
