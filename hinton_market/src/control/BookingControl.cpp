#include "./../../headers/control/BookingControl.h"
#include <QDateTime>
#include "./../../headers/repository/DataRepository.h"


BookingControl::BookingControl(DataRepository* repo):repo(repo) {
    int numFoodStalls = 2;
    int numArtisanStalls = 2;

}
    //i should extract from the db the availability for the stalls
    //need to check if the availability of stalls is and other edge cases

int BookingControl::bookStall(Vendor &vendor, MarketDate &marketDate){ //the person who books it should be implicit, aka whoever is in session, however
        //if not a vendor, the admin can book the stall for someone so must override this function
        //should fiurst check if there is a stall available on that date
        //check if stall is full
    if (!isStallSpotsAvailable(vendor.getCategory(), marketDate)) {//could override this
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
        addFoodStall(s, marketDate); //addStall should be
    } else {
        addArtisanStall(s, marketDate); //addStall should be
    }
    //  a function that's overloaded and add the stall object to the queue, where 
    
    return 0; //success, this can be what the signal waits if 0 then show confirmation of siccess
}

int BookingControl::cancelStall(Vendor &vendor, MarketDate &marketDate){
    //check if it exists ig
    //the stall
    if (vendor.getCategory() == VendorCategory::Food) {
        for (Stall* stall : getFoodStalls(marketDate)) {
            if (stall->getVendor() == vendor.getBusinessName()) {
                if (removeFoodStall(stall, marketDate)) {
                    return 0; //successfully deleted the stall forom the list
                }
            }
        }
        return -1;
    } else if (vendor.getCategory() == VendorCategory::Artisan) {
        for (Stall* stall : getArtisanStalls(marketDate)) {
            if (stall->getVendor() == vendor.getBusinessName()) {
                if (removeArtisanStall(stall, marketDate)) {
                    return 0;
                }
            }
        }
        return -1;
    }
    return -1;
}


int BookingControl::getFoodSpotsAvailable(MarketDate& marketDate) const {
    return repo->getFoodSpotsAvailable(marketDate);
}

int BookingControl::getArtisanSpotsAvailable(MarketDate& marketDate) const {
    return repo->getArtisanSpotsAvailable(marketDate);
}

bool BookingControl::isVendorBooked(VendorCategory category, const QString& vendorName, MarketDate& marketDate) {
    if (!repo) return false;
    return repo->isVendorBooked(category, vendorName, marketDate);
}

bool BookingControl::isStallSpotsAvailable(VendorCategory category, MarketDate& marketDate){
    return repo->isStallSpotsAvailable(category, marketDate);
}


const QList<Stall*>& BookingControl::getFoodStalls(MarketDate& marketDate) const {
    return repo->getFoodStalls(marketDate);
}

const QList<Stall*>& BookingControl::getArtisanStalls(MarketDate& marketDate) const {
    return repo->getArtisanStalls(marketDate);
}

bool BookingControl::addFoodStall(Stall* stall, MarketDate& marketDate) {
    if (stall == nullptr)
        return false;

    return repo->addFoodStall(stall, marketDate);
}

bool BookingControl::addArtisanStall(Stall* stall, MarketDate& marketDate) {
    return repo->addArtisanStall(stall, marketDate);
}

bool BookingControl::removeFoodStall(Stall* stall, MarketDate& marketDate) {
    return repo->removeFoodStall(stall, marketDate);
}

bool BookingControl::removeArtisanStall(Stall* stall, MarketDate& marketDate) {
    return repo->removeArtisanStall(stall, marketDate);
}

Stall* BookingControl::getVendorStall(VendorCategory category, const QString& vendorName, MarketDate& marketDate) {
    return repo->getVendorStall(category, vendorName, marketDate);
}