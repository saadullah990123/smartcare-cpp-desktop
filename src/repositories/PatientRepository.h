#pragma once

#include "../models/Patient.h"

#include <optional>
#include <vector>

class PatientRepository
{
public:
    std::optional<Patient> findById(int patientId) const;
    std::vector<Patient> list(bool activeOnly = true) const;
    std::vector<Patient> search(const QString &text) const;
    bool insert(Patient &patient) const;
    bool update(const Patient &patient) const;
    bool deactivate(int patientId) const;
};
