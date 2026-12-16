#include "MedicalRecord.h"

MedicalRecord::MedicalRecord() = default;

int MedicalRecord::id() const { return id_; }
int MedicalRecord::patientId() const { return patientId_; }
int MedicalRecord::doctorId() const { return doctorId_; }
int MedicalRecord::appointmentId() const { return appointmentId_; }
QDate MedicalRecord::visitDate() const { return visitDate_; }
QString MedicalRecord::notes() const { return notes_; }

void MedicalRecord::setId(int id) { id_ = id; }
void MedicalRecord::setPatientId(int patientId) { patientId_ = patientId; }
void MedicalRecord::setDoctorId(int doctorId) { doctorId_ = doctorId; }
void MedicalRecord::setAppointmentId(int appointmentId) { appointmentId_ = appointmentId; }
void MedicalRecord::setVisitDate(const QDate &visitDate) { visitDate_ = visitDate; }
void MedicalRecord::setNotes(const QString &notes) { notes_ = notes.trimmed(); }

bool MedicalRecord::validate() const
{
    return patientId_ > 0
        && doctorId_ > 0
        && visitDate_.isValid()
        && !notes_.isEmpty();
}
