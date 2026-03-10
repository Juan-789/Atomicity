#ifndef STALL_H
#define STALL_H
#include <string>
//who owns this? should i say the owner of this stall?
//  what kind? artisan or food
// maybe the stall should come with a stall queue or that should be in the in-memory, maybe i can handle that

enum class StallBookingErrors{
    STALLS_ARE_FULL = 1,
    BAD_DOCUMENTATION = 2,
};

enum class StallCategory{
    Artisan,
    Food
};

class Stall {
    private:
        const std::string vendor; //maybe change to non-const
        const StallCategory type;

    public:
        std::string getVendor() { //can get but not set since the vendor is defined in-memory already
            return vendor;
        }
        Stall(std::string name, int user_category){
            vendor = name;

        }
        //make another constructor but for overading this one and working for those admins

};



#endif
