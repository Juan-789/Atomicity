#ifndef BookingControl_H

#define BookingControl_H

#include "./../model/Stall.h"
#include "./../model/Vendor.h"
#include "./../model/MarketDate.h"


class BookingControl{
    public:
        int bookStall(Vendor&, MarketDate&);
        int cancelStall(Vendor&, MarketDate&);
};

#endif