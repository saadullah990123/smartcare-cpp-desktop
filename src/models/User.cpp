#include "User.h"

User::User(UserRole role)
    : role_(role)
{
}

User::User(int id, const QString &name, const QString &email,
           const QString &passwordHash, UserRole role, bool isActive)
    : id_(id),
      name_(name),
      email_(email),
      passwordHash_(passwordHash),
      role_(role),
      isActive_(isActive)
{
}

int User::id() const { return id_; }
QString User::name() const { return name_; }
QString User::email() const { return email_; }
QString User::passwordHash() const { return passwordHash_; }
UserRole User::role() const { return role_; }
bool User::isActive() const { return isActive_; }
bool User::isLoggedIn() const { return isLoggedIn_; }

void User::setId(int id) { id_ = id; }
void User::setName(const QString &name) { name_ = name; }
void User::setEmail(const QString &email) { email_ = email; }
void User::setPasswordHash(const QString &passwordHash) { passwordHash_ = passwordHash; }
void User::setRole(UserRole role) { role_ = role; }
void User::setActive(bool isActive) { isActive_ = isActive; }

void User::login()
{
    if (isActive_)
    {
        isLoggedIn_ = true;
    }
}

void User::logout() { isLoggedIn_ = false; }

bool User::validateCredentials() const
{
    return isActive_ && !email_.trimmed().isEmpty() && !passwordHash_.isEmpty();
}

void User::updateProfile(const QString &name, const QString &email)
{
    name_ = name.trimmed();
    email_ = email.trimmed();
}

QString User::roleName() const { return roleToString(role_); }

QString User::roleToString(UserRole role)
{
    switch (role)
    {
    case UserRole::Admin:
        return QStringLiteral("Admin");
    case UserRole::Doctor:
        return QStringLiteral("Doctor");
    case UserRole::Patient:
        return QStringLiteral("Patient");
    }
    return QString();
}

bool User::stringToRole(const QString &value, UserRole &role)
{
    const QString normalized = value.trimmed().toLower();
    if (normalized == QStringLiteral("admin"))
    {
        role = UserRole::Admin;
    }
    else if (normalized == QStringLiteral("doctor"))
    {
        role = UserRole::Doctor;
    }
    else if (normalized == QStringLiteral("patient"))
    {
        role = UserRole::Patient;
    }
    else
    {
        return false;
    }
    return true;
}
