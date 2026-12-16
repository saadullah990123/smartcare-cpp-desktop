#pragma once

#include "../models/Appointment.h"

#include <optional>
#include <vector>

class AppointmentRepository
{
public:
    std::optional<Appointment> findById(int id) const;
    std::vector<Appointment> list() const;
    std::vector<Appointment> listForDoctor(int doctorId) const;
    std::vector<Appointment> listForPatient(int patientId) const;
    bool insert(Appointment &appointment) const;
    bool updateStatus(int id, AppointmentStatus status) const;
    bool reschedule(int id, const QDate &date, const QTime &time) const;
    bool hasConflictingSlot(int doctorId, const QDate &date, const QTime &time,
                            int excludedId = 0) const;
};
