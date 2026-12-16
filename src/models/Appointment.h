#pragma once

#include <QDate>
#include <QTime>

enum class AppointmentStatus
{
    Pending,
    Confirmed,
    Cancelled,
    Completed,
    NoShow
};

class Appointment
{
public:
    Appointment();

    int id() const;
    int patientId() const;
    int doctorId() const;
    int departmentId() const;
    QDate date() const;
    QTime time() const;
    AppointmentStatus status() const;
    int tokenNumber() const;

    void setId(int id);
    void setPatientId(int patientId);
    void setDoctorId(int doctorId);
    void setDepartmentId(int departmentId);
    void setDate(const QDate &date);
    void setTime(const QTime &time);
    void setStatus(AppointmentStatus status);
    void setTokenNumber(int tokenNumber);

    bool validate() const;
    bool cancel();
    bool reschedule(const QDate &date, const QTime &time);
    bool isActive() const;

    static QString statusToString(AppointmentStatus status);
    static bool stringToStatus(const QString &value, AppointmentStatus &status);

private:
    int id_ = 0;
    int patientId_ = 0;
    int doctorId_ = 0;
    int departmentId_ = 0;
    QDate date_;
    QTime time_;
    AppointmentStatus status_ = AppointmentStatus::Pending;
    int tokenNumber_ = 0;
};
