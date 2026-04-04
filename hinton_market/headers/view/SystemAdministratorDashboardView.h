#ifndef SYSTEMADMINISTRATORDASHBOARDVIEW_H
#define SYSTEMADMINISTRATORDASHBOARDVIEW_H

#include "OrganizerDashboardView.h"

class SystemAdministratorDashboardView : public OrganizerDashboardView
{
    Q_OBJECT

public:
    explicit SystemAdministratorDashboardView(SessionControl* sessionControl,
                                             DataRepository* dataRepository,
                                             BookingControl* bookingControl,
                                             WaitlistControl* waitlistControl,
                                             QWidget* parent = nullptr);
};

#endif