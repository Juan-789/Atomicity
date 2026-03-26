#ifndef BookingControl_H

#define BookingControl_H

#include "./../model/Stall.h"
#include "./../model/Vendor.h"
#include "./../model/MarketDate.h"
class DataRepository;

class BookingControl{
    public:
        explicit BookingControl(DataRepository* repo);
        int bookStall(Vendor&, MarketDate&);
        int cancelStall(Vendor&, MarketDate&);

        int getFoodSpotsAvailable(MarketDate&) const;
        int getArtisanSpotsAvailable(MarketDate&) const;
        
        bool isStallSpotsAvailable(VendorCategory category, MarketDate&); //const maybe??
        bool isVendorBooked(VendorCategory category, const QString& vendorName, MarketDate& date); //slow could be faster on storing the vendor and checking if the date there
        Stall* getVendorStall(VendorCategory category, const QString& vendorName, MarketDate& date); //slow could be faster on storing the vendor and checking if the date there

        const QList<Stall*>& getFoodStalls(MarketDate&) const;
        const QList<Stall*>& getArtisanStalls(MarketDate&) const;

        bool addFoodStall(Stall* stall, MarketDate&);
        bool addArtisanStall(Stall* stall, MarketDate&);

        bool removeFoodStall(Stall* stall, MarketDate&);
        bool removeArtisanStall(Stall* stall, MarketDate&);

        //this should probably be talking to the 
    private:
        int numFoodStalls;
        int numArtisanStalls;
        DataRepository* repo;

};

#endif