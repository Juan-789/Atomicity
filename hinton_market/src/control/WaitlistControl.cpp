#include "./headers/control/WaitlistControl.h"
#include "./headers/repository/DataRepository.h"


WaitlistControl::WaitlistControl(DataRepository* repo)
    : repo(repo)
{}


void WaitlistControl::sortByJoinTime(QList<WaitlistEntry>& entries)
{
    std::sort(entries.begin(), entries.end(),
              [](const WaitlistEntry& a, const WaitlistEntry& b) {
                  return a.getJoinedAt() < b.getJoinedAt();
              });
}

bool WaitlistControl::addToWaitlist(Vendor* vendor, MarketDate* marketDate)
{
    if (!repo || !vendor || !marketDate) return false;

    const QString username = vendor->getUsername();
    const QString date     = marketDate->getDate();
    const VendorCategory cat = vendor->getCategory();

    // only one waitlist per vendor per date (any category)
    QList<WaitlistEntry> vendorEntries = repo->getWaitlistEntriesForVendor(username);
    for (const WaitlistEntry& e : vendorEntries) {
        if (e.getMarketDate() == date) {
            return false;
        }
    }

    // Avoids duplicates for same (username, date, category)
    if (repo->waitlistEntryExists(username, date, cat)) {
        return false;
    }

    WaitlistEntry entry(username, date, cat);
    if (!repo->insertWaitlistEntry(entry)) {
        return false;
    }

    // notification (in-memory for now)
    int position = getPosition(vendor, marketDate);
    repo->addNotification(Notification{
        vendor->getUsername(), 
        "You joined the waitlist for " + date + " — position " + QString::number(position),
        NotificationCategory::System, 
    });

    return true;
}


int WaitlistControl::optOutOfWaitlist(Vendor* vendor, MarketDate* marketDate)
{
    if (!repo || !vendor || !marketDate) return -1;

    const QString username = vendor->getUsername();
    const QString date     = marketDate->getDate();
    const VendorCategory cat = vendor->getCategory();

    // Snapshot the queue before deletion (ordered)
    QList<WaitlistEntry> before = repo->getWaitlistEntriesForDateAndCategory(date, cat);
    sortByJoinTime(before);

    int removedIndex = -1;
    for (int i = 0; i < before.size(); ++i) {
        if (before[i].getVendorUsername() == username) {
            removedIndex = i; // 0-based
            break;
        }
    }
    if (removedIndex == -1) return -1;

    // remove the vendor from waitlist
    bool deleted = repo->deleteWaitlistEntry(username, date, cat);
    if (!deleted) return -1;

    // Notify the vendor who opted out
    repo->addNotification(Notification(
        username,
        "You opted out of the waitlist for " + date,
        NotificationCategory::System
    ));

    // Snapshot the queue after deletion (ordered)
    QList<WaitlistEntry> after = repo->getWaitlistEntriesForDateAndCategory(date, cat);
    sortByJoinTime(after);

    // Notify vendors who moved up:
    // everyone who was behind removedIndex in "before" has improved by 1.
    for (int i = removedIndex; i < after.size(); ++i) {
        // after[i] corresponds to before[i+1] in the old list
        const QString movedUsername = after[i].getVendorUsername();
        const int newPosition = i + 1; // 1-based

        repo->addNotification(Notification(
            movedUsername,
            "Good news! Your waitlist position for " + date +
                " improved to position " + QString::number(newPosition),
            NotificationCategory::System
        ));
    }

    return 0;
}


int WaitlistControl::getPosition(Vendor* vendor, MarketDate* marketDate)
{
    if (!repo || !vendor || !marketDate) return -1;

    const QString username = vendor->getUsername();
    const QString date     = marketDate->getDate();
    const VendorCategory cat = vendor->getCategory();

    QList<WaitlistEntry> entries = repo->getWaitlistEntriesForDateAndCategory(date, cat);
    sortByJoinTime(entries);

    for (int i = 0; i < entries.size(); i++) {
        if (entries[i].getVendorUsername() == username) {
            return i + 1; // 1-based
        }
    }
    return -1;
}


QList<WaitlistEntry> WaitlistControl::getWaitlistEntriesForDate(const QString& marketDate) const
{
    if (!repo) return {};
    QList<WaitlistEntry> entries = repo->getWaitlistEntriesForDate(marketDate);
    sortByJoinTime(entries);
    return entries;
}


QList<WaitlistEntry> WaitlistControl::getWaitlistEntriesForDateAndCategory(const QString& marketDate, VendorCategory category) const
{
    if (!repo) return {};
    QList<WaitlistEntry> entries = repo->getWaitlistEntriesForDateAndCategory(marketDate, category);
    sortByJoinTime(entries);
    return entries;
}


QList<WaitlistEntry> WaitlistControl::getWaitlistEntriesForVendor(const QString& vendorUsername) const
{
    if (!repo) return {};
    return repo->getWaitlistEntriesForVendor(vendorUsername);
}