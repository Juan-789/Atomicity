#ifndef STALL_H
#define STALL_H

#include <QString>
#include "Vendor.h"
#include "MarketDate.h"

class Stall {
    private:
        const QString vendor; //maybe change to non-const
        const VendorCategory type;
        const QString bookingTime;
        MarketDate* marketDate;
    public:
        QString getVendor() const { //can get but not set since the vendor is defined in-memory already
            return vendor;
        }
        Stall(QString name, VendorCategory user_category, QString bookingTime, MarketDate* marketDate) : vendor(name), type(user_category), bookingTime(bookingTime), marketDate(marketDate) {}
        //make another constructor but for overading this one and working for those admins
        QString getBookingTime() const{
            return bookingTime;
        }
        VendorCategory getCategory() const{
            return type;
        }
        MarketDate* getMarketDate() const{
            return marketDate;
        }
};



#endif
