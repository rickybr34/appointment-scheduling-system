#include "Provider.h"
#include <algorithm>


Provider::Provider(int providerID, const std::string& firstName, const std::string& lastName, const Contact& contact)
    : Person(firstName, lastName, contact), m_providerID(providerID) {}

int Provider::getProviderID() const {
    return m_providerID;
}

void Provider::addAvailability(const TimeSlot& slot) {
    if (findSlot(slot.getDateTime()) != nullptr) {
        return;
    }
    // keep slots sorted so available times are listed in order
    auto pos = std::lower_bound(m_availability.begin(), m_availability.end(), slot,
        [](const TimeSlot& a, const TimeSlot& b) { return a.getDateTime() < b.getDateTime(); });
    m_availability.insert(pos, slot);
}

bool Provider::isAvailable(const DateTime& start, int minutes) const {
    if (minutes <= 0 || minutes % SLOT_MINUTES != 0) {
        return false;
    }
    for (int offset = 0; offset < minutes; offset += SLOT_MINUTES) {
        const TimeSlot* slot = findSlot(start.plusMinutes(offset));
        if (slot == nullptr || !slot->isAvailable()) {
            return false;
        }
    }
    return true;
}

std::vector<DateTime> Provider::getAvailableStartTimes(int minutes) const {
    std::vector<DateTime> times;
    for (const TimeSlot& slot : m_availability) {
        if (isAvailable(slot.getDateTime(), minutes)) {
            times.push_back(slot.getDateTime());
        }
    }
    return times;
}

std::vector<DateTime> Provider::getWorkingTimes(const DateTime& date, int minutes) const {
    std::vector<DateTime> times;

    //Checking that the appointment duration is valid
    if (minutes <= 0 || minutes % SLOT_MINUTES != 0) {
        return times;
    }

    //Checking every slot in provider's availability
    for (const TimeSlot& slot : m_availability) {
        DateTime start = slot.getDateTime();

        //Looking only at requested date
        if (start.year != date.year || 
            start.month != date.month ||
            start.day != date.day) {
                continue;
        }

        //Checking if every slot exists
        bool fits = true;

        for (int offset = 0; offset < minutes; offset += SLOT_MINUTES) {
            const TimeSlot* requiredSlot = findSlot(start.plusMinutes(offset));

            if (requiredSlot == nullptr) {
                fits = false;
                break;
            }
        }

        //Adds start time is all required slots exist
        if (fits) {
            times.push_back(start);
        }
    }

    return times;
}

bool Provider::bookSlots(const DateTime& start, int minutes) {
    if (!isAvailable(start, minutes)) {
        return false;
    }
    for (int offset = 0; offset < minutes; offset += SLOT_MINUTES) {
        findSlot(start.plusMinutes(offset))->book();
    }
    return true;
}

bool Provider::freeSlots(const DateTime& start, int minutes) {
    //Checking that minutes are vaild
    if (minutes <= 0 || minutes % SLOT_MINUTES != 0) {
        return false;
    }

    //Checking if all requested slots exits and are booked
    for (int offset = 0; offset < minutes; offset += SLOT_MINUTES) {
        TimeSlot* slot = findSlot(start.plusMinutes(offset));

        if (slot == nullptr || slot->isAvailable()) {
            return false;
        }
    }

    //Freeing all slots
    for (int offset = 0; offset < minutes; offset += SLOT_MINUTES) {
        findSlot(start.plusMinutes(offset))->free();
    }

    //Successfully freed booking
    return true;
}

TimeSlot* Provider::findSlot(const DateTime& dateTime) {
    for (TimeSlot& slot : m_availability) {
        if (slot.getDateTime() == dateTime) {
            return &slot;
        }
    }
    return nullptr;
}

const TimeSlot* Provider::findSlot(const DateTime& dateTime) const {
    for (const TimeSlot& slot : m_availability) {
        if (slot.getDateTime() == dateTime) {
            return &slot;
        }
    }
    return nullptr;
}
