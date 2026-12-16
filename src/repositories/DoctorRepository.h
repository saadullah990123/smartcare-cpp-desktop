#pragma once

#include "../models/Doctor.h"

#include <optional>
#include <vector>

class DoctorRepository
{
public:
    std::optional<Doctor> findById(int doctorId) const;
    std::vector<Doctor> list(bool activeOnly = true) const;
    std::vector<Doctor> search(const QString &text) const;
    bool insert(Doctor &doctor) const;
    bool update(const Doctor &doctor) const;
    bool deactivate(int doctorId) const;
};
