#pragma once

#include "../models/User.h"

class Session
{
public:
    void login(int userId, UserRole role, const QString &name);
    void logout();

    bool isAuthenticated() const;
    int userId() const;
    UserRole role() const;
    QString name() const;

    bool hasRole(UserRole role) const;
    bool hasAdminOrRole(UserRole role) const;

private:
    bool authenticated_ = false;
    int userId_ = 0;
    UserRole role_ = UserRole::Patient;
    QString name_;
};
