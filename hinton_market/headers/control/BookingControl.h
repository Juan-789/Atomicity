#ifndef BookingControl_H

#define BookingControl_H

#include "./../model/Stall.h"
#include "./../model/Vendor.h"
#include "./../model/MarketDate.h"


class BookingControl{
    public:
        StallBookingErrors bookStall(Vendor&, MarketDate&);
};

#endif