#include "../../headers/view/SystemAdministratorDashboardView.h"

SystemAdministratorDashboardView::SystemAdministratorDashboardView(
    SessionControl* sessionControl,
    DataRepository* dataRepository,
    BookingControl* bookingControl,
    WaitlistControl* waitlistControl,
    QWidget* parent)
    : OrganizerDashboardView(sessionControl,
                             dataRepository,
                             bookingControl,
                             waitlistControl,
                             parent)
{
    setDashboardBranding("Admin",
                         "System Administrator Dashboard",
                         "Manage System, Manage Market Operators, Book Stalls, Cancel Bookings, and Manage Waitlists on behalf of Vendors.",
                         "System Administrator");
}