#pragma once

#include "../models/Schedule.h"

#include <optional>
#include <vector>

class ScheduleRepository
{
public:
    std::vector<Schedule> listForDoctor(int doctorId) const;
    std::optional<Schedule> findById(int id) const;
    bool insert(Schedule &schedule) const;
    bool update(const Schedule &schedule) const;
    bool deactivate(int id) const;
};
