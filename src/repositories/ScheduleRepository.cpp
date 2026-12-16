#include "ScheduleRepository.h"
#include "../database/DatabaseManager.h"

#include <QSqlQuery>

namespace
{
std::optional<Schedule> mapSchedule(const QSqlQuery &query)
{
    Schedule schedule;
    schedule.setId(query.value("id").toInt());
    schedule.setDoctorId(query.value("doctor_id").toInt());
    schedule.setDate(QDate::fromString(query.value("date").toString(), Qt::ISODate));
    schedule.setStartTime(QTime::fromString(query.value("start_time").toString(), "HH:mm"));
    schedule.setEndTime(QTime::fromString(query.value("end_time").toString(), "HH:mm"));
    schedule.setSlotDurationMinutes(query.value("slot_duration_minutes").toInt());
    schedule.setActive(query.value("is_active").toInt() == 1);
    return schedule;
}
}

std::vector<Schedule> ScheduleRepository::listForDoctor(int doctorId) const
{
    std::vector<Schedule> schedules;
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "SELECT id, doctor_id, date, start_time, end_time, "
        "slot_duration_minutes, is_active FROM schedules "
        "WHERE doctor_id = :doctorId ORDER BY date, start_time");
    query.bindValue(":doctorId", doctorId);
    if (!query.exec()) {
        return schedules;
    }
    while (query.next()) {
        if (auto schedule = mapSchedule(query)) {
            schedules.push_back(*schedule);
        }
    }
    return schedules;
}

std::optional<Schedule> ScheduleRepository::findById(int id) const
{
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "SELECT id, doctor_id, date, start_time, end_time, "
        "slot_duration_minutes, is_active FROM schedules WHERE id = :id");
    query.bindValue(":id", id);
    if (!query.exec() || !query.next()) {
        return std::nullopt;
    }
    return mapSchedule(query);
}

bool ScheduleRepository::insert(Schedule &schedule) const
{
    if (!schedule.validate()) {
        return false;
    }
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "INSERT INTO schedules("
        "doctor_id, date, start_time, end_time, slot_duration_minutes, is_active) "
        "VALUES(:doctorId, :date, :startTime, :endTime, :duration, :active)");
    query.bindValue(":doctorId", schedule.doctorId());
    query.bindValue(":date", schedule.date().toString(Qt::ISODate));
    query.bindValue(":startTime", schedule.startTime().toString("HH:mm"));
    query.bindValue(":endTime", schedule.endTime().toString("HH:mm"));
    query.bindValue(":duration", schedule.slotDurationMinutes());
    query.bindValue(":active", schedule.isActive() ? 1 : 0);
    if (!query.exec()) {
        return false;
    }
    schedule.setId(query.lastInsertId().toInt());
    return true;
}

bool ScheduleRepository::update(const Schedule &schedule) const
{
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "UPDATE schedules SET doctor_id = :doctorId, date = :date, "
        "start_time = :startTime, end_time = :endTime, "
        "slot_duration_minutes = :duration, is_active = :active "
        "WHERE id = :id");
    query.bindValue(":doctorId", schedule.doctorId());
    query.bindValue(":date", schedule.date().toString(Qt::ISODate));
    query.bindValue(":startTime", schedule.startTime().toString("HH:mm"));
    query.bindValue(":endTime", schedule.endTime().toString("HH:mm"));
    query.bindValue(":duration", schedule.slotDurationMinutes());
    query.bindValue(":active", schedule.isActive() ? 1 : 0);
    query.bindValue(":id", schedule.id());
    return query.exec() && query.numRowsAffected() == 1;
}

bool ScheduleRepository::deactivate(int id) const
{
    QSqlQuery query(DatabaseManager::database());
    query.prepare("UPDATE schedules SET is_active = 0 WHERE id = :id");
    query.bindValue(":id", id);
    return query.exec() && query.numRowsAffected() == 1;
}
