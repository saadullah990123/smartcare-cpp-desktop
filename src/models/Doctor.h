#pragma once

#include "User.h"

#include <QString>

class Doctor : public User
{
public:
    Doctor();
    QString specialization() const;
    int departmentId() const;
    double consultationFee() const;
    QString availability() const;
    QString phone() const;

    void setSpecialization(const QString &specialization);
    void setDepartmentId(int departmentId);
    void setConsultationFee(double consultationFee);
    void setAvailability(const QString &availability);
    void setPhone(const QString &phone);

    void updateAvailability(const QString &availability);
    QString roleName() const override;

private:
    QString specialization_;
    int departmentId_ = 0;
    double consultationFee_ = 0.0;
    QString availability_;
    QString phone_;
};
