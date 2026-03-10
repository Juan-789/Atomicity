#include "./../../headers/control/BookingControl.h"

//need to be given a date type, I am guessing we make a simple class for it, even put it into a misc header,
// since dont need functionality of it but its just a struct
// class Date{
//     public:
//         // std::list<int> days = {1, 2, 3, 4, 5, 6, 7, 8};
//         std::unordered_map<int, std::list<Stall>> dates = {
//             {1, {}},
//             {2, {}},
//             {3, {}},
//             {4, {}},
//             {5, {}},
//             {6, {}},
//         };
// };


    //i should extract from the db the availability for the stalls
    //need to check if the availability of stalls is and other edge cases

StallBookingErrors BookingControl::bookStall(Vendor &vendor, MarketDate &marketDate){ //the person who books it should be implicit, aka whoever is in session, however
        //if not a vendor, the admin can book the stall for someone so must override this function
        //should fiurst check if there is a stall available on that date
        //check if stall is full
    if (!marketDate.isStallSpotsAvailable(vendor.getCategory())) {//could override this
        return  StallBookingErrors::STALLS_ARE_FULL;
        //join waitlist instead>????
    }
    if (!vendor.isComplianceGood()){ // could make the above if into an or
        return StallBookingErrors::BAD_DOCUMENTATION;
    }
    //make a stall entity,
                                //not sure if this a reference tho
    Stall* s = new Stall(vendor.getBusinessName(), vendor.getCategory());
    if (vendor.getCategory() == VendorCategory::Food) {
        marketDate.addFoodStall(s); //addStall should be
    } else {
        marketDate.addArtisanStall(s); //addStall should be
    }
    //  a function that's overloaded and add the stall object to the queue, where 
    
    return StallBookingErrors::SUCCESS; //success, this can be what the signal waits if 0 then show confirmation of siccess
}


