#ifndef WAITLISTENTRY_H
#define WAITLISTENTRY_H

#include <QString>
#include <QDateTime>
#include "VendorCategory.h"

/**
 * @brief WaitlistEntry
 * DB-friendly representation of a vendor's place in the waitlist.
 *
 * Phase 1 (InMemoryImplementor): stored as values in memory.
 * Phase 2 (SQLiteImplementor): stored as a row in a SQL table.
 *
 * Notes:
 * - No raw pointers (Vendor*, MarketDate*) because those cannot be persisted.
 * - No stored position (pos). Position is computed from ordering (joinedAt).
 */
class WaitlistEntry {

public:
    WaitlistEntry();
    WaitlistEntry(const QString& vendorUsername,
                  const QString& marketDate,
                  VendorCategory category,
                  const QDateTime& joinedAt = QDateTime::currentDateTime());

                  
    const QString& getVendorUsername() const;
    const QString& getMarketDate() const;
    VendorCategory getCategory() const;
    const QDateTime& getJoinedAt() const;

    // convenience
    bool matches(const QString& username, const QString& date, VendorCategory category) const;

private:
    QString vendorUsername;   // FK -> vendors.username
    QString marketDate;       // FK -> market_dates.date (ISO)
    VendorCategory category;  // Food / Artisan
    QDateTime joinedAt;       // used for ordering (position)
};

#endif