#pragma once

#include "../models/Department.h"

#include <optional>
#include <vector>

class DepartmentRepository
{
public:
    std::optional<Department> findById(int id) const;
    std::vector<Department> list(bool activeOnly = true) const;
    bool insert(Department &department) const;
    bool update(const Department &department) const;
    bool deactivate(int id) const;
};
