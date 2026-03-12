#include "./../../headers/control/BookingControl.h"
#include <QDateTime>

    //i should extract from the db the availability for the stalls
    //need to check if the availability of stalls is and other edge cases

int BookingControl::bookStall(Vendor &vendor, MarketDate &marketDate){ //the person who books it should be implicit, aka whoever is in session, however
        //if not a vendor, the admin can book the stall for someone so must override this function
        //should fiurst check if there is a stall available on that date
        //check if stall is full
    if (!marketDate.isStallSpotsAvailable(vendor.getCategory())) {//could override this
        return  -2;
        //join waitlist instead>????
    }
    if (!vendor.isComplianceGood()){ // could make the above if into an or
        return -1;
    }

    QString timeString = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm AP");
    //make a stall entity,
                                //not sure if this a reference tho
    Stall* s = new Stall(vendor.getBusinessName(), vendor.getCategory(), timeString);
    if (vendor.getCategory() == VendorCategory::Food) {
        marketDate.addFoodStall(s); //addStall should be
    } else {
        marketDate.addArtisanStall(s); //addStall should be
    }
    //  a function that's overloaded and add the stall object to the queue, where 
    
    return 0; //success, this can be what the signal waits if 0 then show confirmation of siccess
}

int BookingControl::cancelStall(Vendor &vendor, MarketDate &marketDate){
    //check if it exists ig
    //the stall
    if (vendor.getCategory() == VendorCategory::Food) {
        for (Stall* stall : marketDate.getFoodStalls()) {
            if (stall->getVendor() == vendor.getBusinessName()) {
                if (marketDate.removeFoodStall(stall)) {
                    return 0; //successfully deleted the stall forom the list
                }
            }
        }
        return -1;
    } else if (vendor.getCategory() == VendorCategory::Artisan) {
        for (Stall* stall : marketDate.getArtisanStalls()) {
            if (stall->getVendor() == vendor.getBusinessName()) {
                if (marketDate.removeArtisanStall(stall)) {
                    return 0;
                }
            }
        }
        return -1;
    }
}


