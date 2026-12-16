#include "AppointmentRepository.h"
#include "../database/DatabaseManager.h"

#include <QSqlQuery>

namespace
{
std::optional<Appointment> mapAppointment(const QSqlQuery &query)
{
    Appointment appointment;
    appointment.setId(query.value("id").toInt());
    appointment.setPatientId(query.value("patient_id").toInt());
    appointment.setDoctorId(query.value("doctor_id").toInt());
    appointment.setDepartmentId(query.value("department_id").toInt());
    appointment.setDate(QDate::fromString(
        query.value("appointment_date").toString(), Qt::ISODate));
    appointment.setTime(QTime::fromString(
        query.value("appointment_time").toString(), "HH:mm"));
    appointment.setTokenNumber(query.value("token_number").toInt());

    AppointmentStatus status;
    if (!Appointment::stringToStatus(query.value("status").toString(), status)) {
        return std::nullopt;
    }
    appointment.setStatus(status);
    return appointment;
}

const QString APPOINTMENT_COLUMNS =
    "id, patient_id, doctor_id, department_id, appointment_date, "
    "appointment_time, status, token_number";
}

std::optional<Appointment> AppointmentRepository::findById(int id) const
{
    QSqlQuery query(DatabaseManager::database());
    query.prepare("SELECT " + APPOINTMENT_COLUMNS + " FROM appointments WHERE id = :id");
    query.bindValue(":id", id);
    if (!query.exec() || !query.next()) {
        return std::nullopt;
    }
    return mapAppointment(query);
}

std::vector<Appointment> AppointmentRepository::list() const
{
    std::vector<Appointment> appointments;
    QSqlQuery query(DatabaseManager::database());
    if (!query.exec(
            "SELECT " + APPOINTMENT_COLUMNS +
            " FROM appointments ORDER BY appointment_date DESC, appointment_time DESC")) {
        return appointments;
    }
    while (query.next()) {
        if (auto appointment = mapAppointment(query)) {
            appointments.push_back(*appointment);
        }
    }
    return appointments;
}

std::vector<Appointment> AppointmentRepository::listForDoctor(int doctorId) const
{
    std::vector<Appointment> appointments;
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "SELECT " + APPOINTMENT_COLUMNS +
        " FROM appointments WHERE doctor_id = :doctorId "
        "ORDER BY appointment_date, appointment_time");
    query.bindValue(":doctorId", doctorId);
    if (!query.exec()) {
        return appointments;
    }
    while (query.next()) {
        if (auto appointment = mapAppointment(query)) {
            appointments.push_back(*appointment);
        }
    }
    return appointments;
}

std::vector<Appointment> AppointmentRepository::listForPatient(int patientId) const
{
    std::vector<Appointment> appointments;
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "SELECT " + APPOINTMENT_COLUMNS +
        " FROM appointments WHERE patient_id = :patientId "
        "ORDER BY appointment_date DESC, appointment_time DESC");
    query.bindValue(":patientId", patientId);
    if (!query.exec()) {
        return appointments;
    }
    while (query.next()) {
        if (auto appointment = mapAppointment(query)) {
            appointments.push_back(*appointment);
        }
    }
    return appointments;
}

bool AppointmentRepository::insert(Appointment &appointment) const
{
    if (!appointment.validate()
        || hasConflictingSlot(
            appointment.doctorId(),
            appointment.date(),
            appointment.time())) {
        return false;
    }
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "INSERT INTO appointments("
        "patient_id, doctor_id, department_id, appointment_date, "
        "appointment_time, status, token_number) "
        "VALUES(:patientId, :doctorId, :departmentId, :date, "
        ":time, :status, :token)");
    query.bindValue(":patientId", appointment.patientId());
    query.bindValue(":doctorId", appointment.doctorId());
    query.bindValue(":departmentId", appointment.departmentId());
    query.bindValue(":date", appointment.date().toString(Qt::ISODate));
    query.bindValue(":time", appointment.time().toString("HH:mm"));
    query.bindValue(":status", Appointment::statusToString(appointment.status()));
    query.bindValue(":token", appointment.tokenNumber());
    if (!query.exec()) {
        return false;
    }
    appointment.setId(query.lastInsertId().toInt());
    return true;
}

bool AppointmentRepository::updateStatus(int id, AppointmentStatus status) const
{
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "UPDATE appointments SET status = :status, updated_at = datetime('now') "
        "WHERE id = :id");
    query.bindValue(":status", Appointment::statusToString(status));
    query.bindValue(":id", id);
    return query.exec() && query.numRowsAffected() == 1;
}

bool AppointmentRepository::reschedule(int id, const QDate &date, const QTime &time) const
{
    QSqlQuery lookup(DatabaseManager::database());
    lookup.prepare(
        "SELECT doctor_id FROM appointments "
        "WHERE id = :id");
    lookup.bindValue(":id", id);
    if (!lookup.exec() || !lookup.next()) {
        return false;
    }
    const int doctorId = lookup.value("doctor_id").toInt();
    if (hasConflictingSlot(doctorId, date, time, id)) {
        return false;
    }

    QSqlQuery update(DatabaseManager::database());
    update.prepare(
        "UPDATE appointments "
        "SET appointment_date = :date, appointment_time = :time, "
        "status = 'Pending', updated_at = datetime('now') WHERE id = :id");
    update.bindValue(":date", date.toString(Qt::ISODate));
    update.bindValue(":time", time.toString("HH:mm"));
    update.bindValue(":id", id);
    return update.exec() && update.numRowsAffected() == 1;
}

bool AppointmentRepository::hasConflictingSlot(
    int doctorId, const QDate &date, const QTime &time, int excludedId) const
{
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "SELECT 1 FROM appointments "
        "WHERE doctor_id = :doctorId "
        "AND appointment_date = :date "
        "AND appointment_time = :time "
        "AND status IN ('Pending', 'Confirmed') "
        "AND id != :excludedId LIMIT 1");
    query.bindValue(":doctorId", doctorId);
    query.bindValue(":date", date.toString(Qt::ISODate));
    query.bindValue(":time", time.toString("HH:mm"));
    query.bindValue(":excludedId", excludedId);
    return query.exec() && query.next();
}
