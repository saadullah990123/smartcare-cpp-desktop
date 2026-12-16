#pragma once

#include "../models/MedicalRecord.h"

#include <optional>
#include <vector>

class MedicalRecordRepository
{
public:
    std::optional<MedicalRecord> findById(int id) const;
    std::vector<MedicalRecord> listForPatient(int patientId) const;
    std::vector<MedicalRecord> listForDoctor(int doctorId) const;
    bool insert(MedicalRecord &record) const;
    bool update(const MedicalRecord &record) const;
};
