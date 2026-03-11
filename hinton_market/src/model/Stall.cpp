#include "./../../Stall.h"


Stall(&user, &date) {
    this.vendor = user.name;
    this.type = user.category;
}


// Confirmation message displayed upon successful booking.
// Booking appears on the vendor's status dashboard.
// Enforce a maximum of 2 artisan or food vendors per market day.
// Update stall booking status in the market schedule.
// Add to the vendor’s booked stall