#include <Waitlist.h>

int Waitlist::waitlistAddition(int providerID, int patientID,
                                int appointmentID, DateTime requestedTime, AppointmentType type) {
    WaitListEntry entry;

    entry.patientID = patientID;
    entry.providerID = providerID;
    entry.requestedTime = requestedTime;
    entry.appointmentID = appointmentID;
    entry.requestID = m_nextRequestID++;

    m_waitlist[entry.requestedTime].push_back(entry);

    return entry.requestID;
}

bool Waitlist::removeRequest(int requestID) {
    //Searches through each date/time in sorted map
    for (auto timeIt = m_waitlist.begin(); timeIt != m_waitlist.end(); timeIt++) {
        
        //Switching to vector of requests for this date/time
        auto& requests = timeIt->second;

        //Searchs through each request
        for (auto requestIt = requests.begin(); requestIt != requests.end(); requestIt++) {

            //Finding a match
            if (requestIt->requestID == requestID) {

                //Removing the request
                requests.erase(requestIt);

                //Removing the vector date/time if no request exist
                if (requests.empty()) {
                    m_waitlist.erase(timeIt);
                }
                
                //Successful removal
                return true;
            }
        }
    }

    //RequstID was not found
    return false;
}

bool Waitlist::isEmpty() const {
    return m_waitlist.empty();
}

std::vector<WaitListEntry> Waitlist::getRequests() const {
    std::vector<WaitListEntry> requests;

    //Goes through each date/time in sorted map
    for (const auto& timeDate : m_waitlist) {
        //Goes through each request for that date/time
        for (const auto& request : timeDate.second) {
            requests.push_back(request);
        }
    }
    return requests;
}