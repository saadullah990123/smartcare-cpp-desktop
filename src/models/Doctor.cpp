#include "Doctor.h"
using namespace std;
Doctor::Doctor()
    : User(UserRole::Doctor)
{
}

QString Doctor::specialization() const { return specialization_; }
int Doctor::departmentId() const { return departmentId_; }
double Doctor::consultationFee() const { return consultationFee_; }
QString Doctor::availability() const { return availability_; }
QString Doctor::phone() const { return phone_; }

void Doctor::setSpecialization(const QString &specialization)
{
    specialization_ = specialization.trimmed();
}

void Doctor::setDepartmentId(int departmentId) { departmentId_ = departmentId; }

void Doctor::setConsultationFee(double consultationFee)
{
    consultationFee_ = consultationFee >= 0.0 ? consultationFee : 0.0;
}

void Doctor::setAvailability(const QString &availability)
{
    availability_ = availability.trimmed();
}

void Doctor::setPhone(const QString &phone)
{
    phone_ = phone.trimmed();
}

void Doctor::updateAvailability(const QString &availability)
{
    setAvailability(availability);
}

QString Doctor::roleName() const { return QStringLiteral("Doctor"); }
