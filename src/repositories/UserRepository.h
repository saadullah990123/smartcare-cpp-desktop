#pragma once

#include "../models/User.h"

#include <optional>
#include <vector>

class UserRepository
{
public:
    std::optional<User> findById(int id) const;
    std::optional<User> findByEmail(const QString &email) const;
    std::vector<User> list() const;
    bool insert(User &user) const;
    bool updateProfile(const User &user) const;
    bool deactivate(int id) const;
};
