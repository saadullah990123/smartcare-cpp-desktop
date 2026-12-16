#pragma once

#include <QString>

enum class UserRole
{
    Admin,
    Doctor,
    Patient
};

class User
{
public:
    explicit User(UserRole role = UserRole::Patient);
    User(int id, const QString &name, const QString &email,
         const QString &passwordHash, UserRole role, bool isActive);
    virtual ~User() = default;

    int id() const;
    QString name() const;
    QString email() const;
    QString passwordHash() const;
    UserRole role() const;
    bool isActive() const;
    bool isLoggedIn() const;

    void setId(int id);
    void setName(const QString &name);
    void setEmail(const QString &email);
    void setPasswordHash(const QString &passwordHash);
    void setRole(UserRole role);
    void setActive(bool isActive);

    void login();
    void logout();
    bool validateCredentials() const;
    void updateProfile(const QString &name, const QString &email);
    virtual QString roleName() const;

    static QString roleToString(UserRole role);
    static bool stringToRole(const QString &value, UserRole &role);

private:
    int id_ = 0;
    QString name_;
    QString email_;
    QString passwordHash_;
    UserRole role_;
    bool isActive_ = true;
    bool isLoggedIn_ = false;
};
