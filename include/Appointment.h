#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <string>
#include "TimeSlot.h"

// Each type has a fixed length that is a multiple of SLOT_MINUTES
enum class AppointmentType { FollowUp, Checkup, NewPatient };
enum class AppointmentStatus {Scheduled, Cancelled, Waitlisted, Completed};

int getDurationMinutes(AppointmentType type);
std::string toString(AppointmentType type);

class Appointment {
public:
    Appointment(int appointmentID, int patientID, int providerID, const DateTime& dateTime, AppointmentType type);

    int getAppointmentID() const;
    int getPatientID() const;
    int getProviderID() const;
    const DateTime& getDateTime() const;
    AppointmentType getType() const;
    int getDurationMinutes() const;
    AppointmentStatus getStatus() const;
    void setStatus(AppointmentStatus status);
    std::string toStringAppStatus(AppointmentStatus status) const;

private:
    int m_appointmentID;
    int m_patientID;
    int m_providerID;
    DateTime m_dateTime;
    AppointmentType m_type;
    AppointmentStatus m_status = AppointmentStatus::Scheduled;
};

#endif
