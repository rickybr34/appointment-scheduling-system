#ifndef WAITLIST_H
#define WAITLIST_H

#include <string.h>
#include <map>
#include <vector>
#include <Appointment.h>

//NOTE: Many parts are commented out since they need items in branch 4-create-appointment

//Info stored in the waitlist
struct WaitListEntry {
    int patientID;
    int providerID;
    int requestID;
    // DateTime requestedTime;
    // AppointmentType Type;
};

class Waitlist {
    private:
        //Sorted map of waitlisted appointments
        // std::map<DateTime, std::vector<WaitListEntry>> m_waitlist;
        int m_nextRequestID = 1;

    public:
        int addRequest(const WaitListEntry& entry);

        bool removeRequest(int requestID);
        
        bool isEmpty() const;
};

#endif