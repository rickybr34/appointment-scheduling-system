#ifndef WAITLIST_H
#define WAITLIST_H

#include <string.h>
#include <map>
#include <vector>
#include "Appointment.h"

//Info stored in the waitlist
struct WaitListEntry {
    int patientID;
    int providerID;
    int requestID;
    int appointmentID;
    DateTime requestedTime;
    AppointmentType type;
};

class Waitlist {
    private:
        //Sorted map of waitlisted appointments
        std::map<DateTime, std::vector<WaitListEntry>> m_waitlist;
        int m_nextRequestID = 1;

    public:
        //Adds a patient appointment to the waitlist
        int waitlistAddition(int providerID, int patientID, 
                                int appointmentID, DateTime requestedTime, AppointmentType type);

        //Removes an waitlisted appointment by it's ID
        bool removeRequest(int requestID);

        //Searches for requests that match given date/time and providerID 
        std::vector<WaitListEntry> getMatchRequests(int providerID, DateTime date) const;
        
        //Checks if the waitlist is empty
        bool isEmpty() const;

        //Returns all requests in order
        std::vector<WaitListEntry> getRequests() const;
};

#endif