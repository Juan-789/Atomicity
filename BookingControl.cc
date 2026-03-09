#include <list>
#include "stall.h"
#include <unordered_map>


//need to be given a date type, I am guessing we make a simple class for it, even put it into a misc header,
// since dont need functionality of it but its just a struct
class Date{
    public:
        // std::list<int> days = {1, 2, 3, 4, 5, 6, 7, 8};
        std::unordered_map<int, std::list<Stall>> dates = {
            {1, {}},
            {2, {}},
            {3, {}},
            {4, {}},
            {5, {}},
            {6, {}},
        };
};
enum class StallCategory{
    Artisan,
    Food
};

class BookingController {
    //i should extract from the db the availability for the stalls
    //need to check if the availability of stalls is and other edge cases

    int bookStall(Date day, StallCategory kind, ){ //the person who books it should be implicit, aka whoever is in session, however
        //if not a vendor, the admin can book the stall for someone so must override this function
        //should fiurst check if there is a stall available on that date
    }
    bool stallAvailability(Date day, StallCategory kind) {
        return false;
    }
}
