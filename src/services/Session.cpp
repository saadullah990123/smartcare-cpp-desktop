#include "Session.h"

void Session::login(int userId, UserRole role, const QString &name)
{
    authenticated_ = true;
    userId_ = userId;
    role_ = role;
    name_ = name;
}

void Session::logout()
{
    authenticated_ = false;
    userId_ = 0;
    role_ = UserRole::Patient;
    name_.clear();
}

bool Session::isAuthenticated() const { return authenticated_; }
int Session::userId() const { return userId_; }
UserRole Session::role() const { return role_; }
QString Session::name() const { return name_; }
bool Session::hasRole(UserRole role) const
{
    return authenticated_ && role_ == role;
}

bool Session::hasAdminOrRole(UserRole role) const
{
    return authenticated_
        && (role_ == UserRole::Admin || role_ == role);
}
