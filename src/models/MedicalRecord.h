#pragma once

#include <QDate>
#include <QString>

class MedicalRecord
{
public:
    MedicalRecord();

    int id() const;
    int patientId() const;
    int doctorId() const;
    int appointmentId() const;
    QDate visitDate() const;
    QString notes() const;

    void setId(int id);
    void setPatientId(int patientId);
    void setDoctorId(int doctorId);
    void setAppointmentId(int appointmentId);
    void setVisitDate(const QDate &visitDate);
    void setNotes(const QString &notes);
    bool validate() const;

private:
    int id_ = 0;
    int patientId_ = 0;
    int doctorId_ = 0;
    int appointmentId_ = 0;
    QDate visitDate_;
    QString notes_;
};
