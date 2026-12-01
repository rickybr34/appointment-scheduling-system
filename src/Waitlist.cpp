#include <Waitlist.h>

//Adds an appointment to the waitlist
int Waitlist::addRequest(const WaitListEntry& entry) {
    int requestID = m_nextRequestID++;

    WaitListEntry newEntry = entry;
    newEntry.requestID = requestID;

    // m_waitlist[newEntry.requestedTime].push_back(newEntry);

    return requestID;
}

// bool Waitlist::removeRequest(int requestID) {
//     //Searches through each date/time in sorted map
//     for (auto timeIt = m_waitlist.begin(); timeIt != m_waitlist.end(); timeIt++) {
        
//         //Switching to vector of requests for this date/time
//         auto& requests = timeIt->second;

//         //Searchs through each request
//         for (auto requestIt = requests.begin(); requestIt != requests.end(); requestIt++) {

//             //Finding a match
//             if (requestIt->requestID == requestID) {

//                 //Removing the request
//                 requests.erase(requestIt);

//                 //Removing the vector date/time if no request exist
//                 if (requests.empty()) {
//                     m_waitlist.erase(timeIt);
//                 }
                
//                 //Successful removal
//                 return true;
//             }
//         }
//     }

//     //RequstID was not found
//     return false;
// }

// bool Waitlist::isEmpty() const {
//     return m_waitlist.empty();
// }