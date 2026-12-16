#pragma once

#include "User.h"

#include <QDate>
#include <QString>

class Patient : public User
{
public:
    Patient();
    QString phone() const;
    QString address() const;
    QDate dateOfBirth() const;
    QString gender() const;

    void setPhone(const QString &phone);
    void setAddress(const QString &address);
    void setDateOfBirth(const QDate &dateOfBirth);
    void setGender(const QString &gender);
    QString roleName() const override;

private:
    QString phone_;
    QString address_;
    QDate dateOfBirth_;
    QString gender_;
};
