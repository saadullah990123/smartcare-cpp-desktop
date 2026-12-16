#include "AuthService.h"
#include "../repositories/UserRepository.h"
#include "../utils/PasswordHasher.h"

#include <QRegularExpression>

bool AuthService::authenticate(const QString &email, const QString &password,
                               Session &session) const
{
    const QString normalizedEmail = email.trimmed().toLower();
    if (normalizedEmail.isEmpty() || password.isEmpty()) {
        return false;
    }

    UserRepository repository;
    const auto user = repository.findByEmail(normalizedEmail);
    if (!user || !user->isActive()) {
        return false;
    }
    if (!PasswordHasher::verifyPassword(password, user->passwordHash())) {
        return false;
    }

    session.login(user->id(), user->role(), user->name());
    return true;
}

bool AuthService::registerUser(const QString &name, const QString &email,
                               const QString &password, UserRole role) const
{
    const QString normalizedName = name.trimmed();
    const QString normalizedEmail = email.trimmed().toLower();
    if (normalizedName.isEmpty()
        || normalizedEmail.isEmpty()
        || password.size() < 10
        || !normalizedEmail.contains('@')) {
        return false;
    }

    UserRepository repository;
    if (repository.findByEmail(normalizedEmail)) {
        return false;
    }

    const QString passwordHash = PasswordHasher::hashPassword(password);
    if (passwordHash.isEmpty()) {
        return false;
    }

    User user(role);
    user.setName(normalizedName);
    user.setEmail(normalizedEmail);
    user.setPasswordHash(passwordHash);
    user.setActive(true);
    return repository.insert(user);
}

void AuthService::logout(Session &session) const
{
    session.logout();
}

bool AuthService::checkPermission(const Session &session,
                                  UserRole requiredRole) const
{
    if (!session.isAuthenticated()) {
        return false;
    }
    if (session.role() == UserRole::Admin) {
        return true;
    }
    return session.role() == requiredRole;
}

bool AuthService::canAccessOwnPatient(const Session &session,
                                      int patientUserId) const
{
    if (!session.isAuthenticated()) {
        return false;
    }
    if (session.role() == UserRole::Admin) {
        return true;
    }
    return session.role() == UserRole::Patient
        && session.userId() == patientUserId;
}

bool AuthService::canAccessOwnDoctor(const Session &session,
                                     int doctorUserId) const
{
    if (!session.isAuthenticated()) {
        return false;
    }
    if (session.role() == UserRole::Admin) {
        return true;
    }
    return session.role() == UserRole::Doctor
        && session.userId() == doctorUserId;
}
