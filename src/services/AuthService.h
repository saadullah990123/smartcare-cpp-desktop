#pragma once

#include "Session.h"
#include "../models/User.h"

class AuthService
{
public:
    bool authenticate(const QString &email, const QString &password,
                      Session &session) const;
    bool registerUser(const QString &name, const QString &email,
                      const QString &password, UserRole role) const;
    void logout(Session &session) const;

    bool checkPermission(const Session &session, UserRole requiredRole) const;
    bool canAccessOwnPatient(const Session &session, int patientUserId) const;
    bool canAccessOwnDoctor(const Session &session, int doctorUserId) const;
};
