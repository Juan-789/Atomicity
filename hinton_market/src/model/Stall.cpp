//#include "../../headers/model/Stall.h"

//int main(void) {
//    // i should book a stall as a user and then that should be owned by me
//    bool bookStall(user, date)

//    return 0;
//}

//bool Stall::bookStall(&user, &date){
//    //check if stall is full
//    if (date.isQueueFull(user.category)) {//could override this
//        return false;
//        //join waitlist instead>????
//    }
//    if (!user.documentation){ // could make the above if into an or
//        return false;
//    }
//    //make a stall entity,
//                                //not sure if this a reference tho
//    Stall s = Stall(user.name, user.category);
//    date.addStall(user.category, &s); //addStall should be
//    //  a function that's overloaded and add the stall object to the queue, where

//}

//Stall(&user, &date) {
//    this.vendor = user.name;
//    this.type = user.category;
//}


//// Confirmation message displayed upon successful booking.
//// Booking appears on the vendor's status dashboard.
//// Enforce a maximum of 2 artisan or food vendors per market day.
//// Update stall booking status in the market schedule.
//// Add to the vendor’s booked stall
