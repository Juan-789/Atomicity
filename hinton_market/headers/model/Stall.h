#ifndef STALL_H
#define STALL_H

#include <QString>
#include "Vendor.h"
#include "MarketDate.h"

class Stall {
    private:
        const QString vendor; //maybe change to non-const
        // const StallCategory type;
        const VendorCategory type;
        const QString bookingTime;
        // MarketDate* marketDate;
    
    public:
        QString getVendor() { //can get but not set since the vendor is defined in-memory already
            return vendor;
        }
        Stall(QString name, VendorCategory user_category, QString bookingTime) : vendor(name), type(user_category), bookingTime(bookingTime) {}
        //make another constructor but for overading this one and working for those admins
        QString getBookingTime() {
            return bookingTime;
        }
        VendorCategory getCategory() {
            return type;
        }
};



#endif
