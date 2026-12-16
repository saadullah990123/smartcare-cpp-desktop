#include "Patient.h"

Patient::Patient()
    : User(UserRole::Patient)
{
}

QString Patient::phone() const { return phone_; }
QString Patient::address() const { return address_; }
QDate Patient::dateOfBirth() const { return dateOfBirth_; }
QString Patient::gender() const { return gender_; }

void Patient::setPhone(const QString &phone) { phone_ = phone.trimmed(); }
void Patient::setAddress(const QString &address) { address_ = address.trimmed(); }
void Patient::setDateOfBirth(const QDate &dateOfBirth) { dateOfBirth_ = dateOfBirth; }
void Patient::setGender(const QString &gender) { gender_ = gender.trimmed(); }
QString Patient::roleName() const { return QStringLiteral("Patient"); }
