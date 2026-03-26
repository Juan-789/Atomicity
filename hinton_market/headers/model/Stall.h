#ifndef STALL_H
#define STALL_H

#include <QString>
#include "Vendor.h"
//who owns this? should i say the owner of this stall?
//  what kind? artisan or food
// maybe the stall should come with a stall queue or that should be in the in-memory, maybe i can handle that

// enum class StallBookingErrors{ //chANGE TO INTS 
//     SUCCESS = 0,
//     STALLS_ARE_FULL = 1,
//     BAD_DOCUMENTATION = 2,
// };

class Stall {
    private:
        const QString vendor; //maybe change to non-const
        // const StallCategory type;
        const VendorCategory type;
        const QString bookingTime;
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
