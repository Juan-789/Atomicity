#ifndef WAITLISTCONTROL_H
#define WAITLISTCONTROL_H

#include "./headers/model/WaitlistEntry.h"
#include <QList>

class Waitlist {

public:
    Waitlist();

    int getNumPlacement(); // number of people in the waitlist
    int isInWaitlist(const QString& username);  // returns position in array, else return -1
    bool addToWaitlist(WaitlistEntry* entry);
    bool optOutOfWaitlist(WaitlistEntry* entry);

private:
    QList<WaitlistEntry*> queue;
};

#endif
