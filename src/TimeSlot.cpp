#include "TimeSlot.h"
#include <cstdio>
#include <tuple>

bool DateTime::operator==(const DateTime& other) const {
    return std::tie(year, month, day, hour, minute) ==
           std::tie(other.year, other.month, other.day, other.hour, other.minute);
}

bool DateTime::operator<(const DateTime& other) const {
    return std::tie(year, month, day, hour, minute) <
           std::tie(other.year, other.month, other.day, other.hour, other.minute);
}

namespace {
int daysInMonth(int year, int month) {
    constexpr int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const bool leapYear = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    return days[month - 1] + (month == 2 && leapYear);
}
}

DateTime DateTime::plusMinutes(int minutes) const {
    constexpr int minutesPerDay = 24 * 60;
    const long long total = hour * 60LL + minute + minutes;
    DateTime result = *this;
    if (month < 1 || month > 12 || day < 1 || day > daysInMonth(year, month)) {
        result.hour = static_cast<int>(total / 60);
        result.minute = static_cast<int>(total % 60);
        return result;
    }

    int dayOffset = static_cast<int>(total / minutesPerDay);
    int minuteOfDay = static_cast<int>(total % minutesPerDay);
    if (minuteOfDay < 0) {
        minuteOfDay += minutesPerDay;
        --dayOffset;
    }

    result.hour = minuteOfDay / 60;
    result.minute = minuteOfDay % 60;
    result.day += dayOffset;
    while (result.day > daysInMonth(result.year, result.month)) {
        result.day -= daysInMonth(result.year, result.month);
        if (++result.month == 13) {
            result.month = 1;
            ++result.year;
        }
    }
    while (result.day < 1) {
        if (--result.month == 0) {
            result.month = 12;
            --result.year;
        }
        result.day += daysInMonth(result.year, result.month);
    }
    return result;
}

std::string DateTime::toString() const {
    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d %02d:%02d", year, month, day, hour, minute);
    return buffer;
}

TimeSlot::TimeSlot(const DateTime& dateTime) : m_dateTime(dateTime) {}

const DateTime& TimeSlot::getDateTime() const {
    return m_dateTime;
}
bool TimeSlot::isAvailable() const {
    return m_open;
}
void TimeSlot::book() {
    m_open = false;
}
void TimeSlot::free() {
    m_open = true;
}
