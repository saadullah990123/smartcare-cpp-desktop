#include "MedicalRecordRepository.h"
#include "../database/DatabaseManager.h"

#include <QSqlQuery>
#include <QVariant>

namespace
{
std::optional<MedicalRecord> mapRecord(const QSqlQuery &query)
{
    MedicalRecord record;
    record.setId(query.value("id").toInt());
    record.setPatientId(query.value("patient_id").toInt());
    record.setDoctorId(query.value("doctor_id").toInt());
    record.setAppointmentId(query.value("appointment_id").isNull()
                               ? 0
                               : query.value("appointment_id").toInt());
    record.setVisitDate(QDate::fromString(
        query.value("visit_date").toString(), Qt::ISODate));
    record.setNotes(query.value("notes").toString());
    return record;
}

const QString RECORD_COLUMNS =
    "id, patient_id, doctor_id, appointment_id, visit_date, notes";
}

std::optional<MedicalRecord> MedicalRecordRepository::findById(int id) const
{
    QSqlQuery query(DatabaseManager::database());
    query.prepare("SELECT " + RECORD_COLUMNS + " FROM medical_records WHERE id = :id");
    query.bindValue(":id", id);
    if (!query.exec() || !query.next()) {
        return std::nullopt;
    }
    return mapRecord(query);
}

std::vector<MedicalRecord> MedicalRecordRepository::listForPatient(int patientId) const
{
    std::vector<MedicalRecord> records;
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "SELECT " + RECORD_COLUMNS +
        " FROM medical_records WHERE patient_id = :patientId "
        "ORDER BY visit_date DESC");
    query.bindValue(":patientId", patientId);
    if (!query.exec()) {
        return records;
    }
    while (query.next()) {
        if (auto record = mapRecord(query)) {
            records.push_back(*record);
        }
    }
    return records;
}

std::vector<MedicalRecord> MedicalRecordRepository::listForDoctor(int doctorId) const
{
    std::vector<MedicalRecord> records;
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "SELECT " + RECORD_COLUMNS +
        " FROM medical_records WHERE doctor_id = :doctorId "
        "ORDER BY visit_date DESC");
    query.bindValue(":doctorId", doctorId);
    if (!query.exec()) {
        return records;
    }
    while (query.next()) {
        if (auto record = mapRecord(query)) {
            records.push_back(*record);
        }
    }
    return records;
}

bool MedicalRecordRepository::insert(MedicalRecord &record) const
{
    if (!record.validate()) {
        return false;
    }
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "INSERT INTO medical_records("
        "patient_id, doctor_id, appointment_id, visit_date, notes) "
        "VALUES(:patientId, :doctorId, :appointmentId, :visitDate, :notes)");
    query.bindValue(":patientId", record.patientId());
    query.bindValue(":doctorId", record.doctorId());
    query.bindValue(":appointmentId",
                    record.appointmentId() > 0
                        ? QVariant(record.appointmentId())
                        : QVariant());
    query.bindValue(":visitDate", record.visitDate().toString(Qt::ISODate));
    query.bindValue(":notes", record.notes());
    if (!query.exec()) {
        return false;
    }
    record.setId(query.lastInsertId().toInt());
    return true;
}

bool MedicalRecordRepository::update(const MedicalRecord &record) const
{
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "UPDATE medical_records SET notes = :notes, "
        "visit_date = :visitDate, updated_at = datetime('now') "
        "WHERE id = :id");
    query.bindValue(":notes", record.notes());
    query.bindValue(":visitDate", record.visitDate().toString(Qt::ISODate));
    query.bindValue(":id", record.id());
    return query.exec() && query.numRowsAffected() == 1;
}
