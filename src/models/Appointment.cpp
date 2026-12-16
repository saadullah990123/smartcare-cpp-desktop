#include "Appointment.h"

#include <QString>

Appointment::Appointment() = default;

int Appointment::id() const { return id_; }
int Appointment::patientId() const { return patientId_; }
int Appointment::doctorId() const { return doctorId_; }
int Appointment::departmentId() const { return departmentId_; }
QDate Appointment::date() const { return date_; }
QTime Appointment::time() const { return time_; }
AppointmentStatus Appointment::status() const { return status_; }
int Appointment::tokenNumber() const { return tokenNumber_; }

void Appointment::setId(int id) { id_ = id; }
void Appointment::setPatientId(int patientId) { patientId_ = patientId; }
void Appointment::setDoctorId(int doctorId) { doctorId_ = doctorId; }
void Appointment::setDepartmentId(int departmentId) { departmentId_ = departmentId; }
void Appointment::setDate(const QDate &date) { date_ = date; }
void Appointment::setTime(const QTime &time) { time_ = time; }
void Appointment::setStatus(AppointmentStatus status) { status_ = status; }
void Appointment::setTokenNumber(int tokenNumber) { tokenNumber_ = tokenNumber; }

bool Appointment::validate() const
{
    return patientId_ > 0
        && doctorId_ > 0
        && departmentId_ > 0
        && date_.isValid()
        && time_.isValid()
        && tokenNumber_ > 0;
}

bool Appointment::cancel()
{
    if (status_ == AppointmentStatus::Completed
        || status_ == AppointmentStatus::Cancelled) {
        return false;
    }
    status_ = AppointmentStatus::Cancelled;
    return true;
}

bool Appointment::reschedule(const QDate &date, const QTime &time)
{
    if (!date.isValid() || !time.isValid()
        || status_ == AppointmentStatus::Cancelled
        || status_ == AppointmentStatus::Completed) {
        return false;
    }
    date_ = date;
    time_ = time;
    if (status_ == AppointmentStatus::Confirmed) {
        status_ = AppointmentStatus::Pending;
    }
    return true;
}

bool Appointment::isActive() const
{
    return status_ == AppointmentStatus::Pending
        || status_ == AppointmentStatus::Confirmed;
}

QString Appointment::statusToString(AppointmentStatus status)
{
    switch (status) {
    case AppointmentStatus::Pending: return QStringLiteral("Pending");
    case AppointmentStatus::Confirmed: return QStringLiteral("Confirmed");
    case AppointmentStatus::Cancelled: return QStringLiteral("Cancelled");
    case AppointmentStatus::Completed: return QStringLiteral("Completed");
    case AppointmentStatus::NoShow: return QStringLiteral("NoShow");
    }
    return QString();
}

bool Appointment::stringToStatus(const QString &value, AppointmentStatus &status)
{
    const QString normalized = value.trimmed().toLower();
    if (normalized == QStringLiteral("pending")) status = AppointmentStatus::Pending;
    else if (normalized == QStringLiteral("confirmed")) status = AppointmentStatus::Confirmed;
    else if (normalized == QStringLiteral("cancelled")) status = AppointmentStatus::Cancelled;
    else if (normalized == QStringLiteral("completed")) status = AppointmentStatus::Completed;
    else if (normalized == QStringLiteral("noshow")) status = AppointmentStatus::NoShow;
    else return false;
    return true;
}
