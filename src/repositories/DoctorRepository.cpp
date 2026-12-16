#include "DoctorRepository.h"
#include "../database/DatabaseManager.h"

#include <QSqlQuery>

namespace
{
std::optional<Doctor> mapDoctor(const QSqlQuery &query)
{
    Doctor doctor;
    doctor.setId(query.value("doctor_id").toInt());
    doctor.setName(query.value("name").toString());
    doctor.setEmail(query.value("email").toString());
    doctor.setPasswordHash(query.value("password_hash").toString());
    doctor.setActive(query.value("is_active").toInt() == 1);
    doctor.setDepartmentId(query.value("department_id").toInt());
    doctor.setSpecialization(query.value("specialization").toString());
    doctor.setPhone(query.value("phone").toString());
    doctor.setConsultationFee(query.value("consultation_fee").toDouble());
    return doctor;
}
}

std::optional<Doctor> DoctorRepository::findById(int doctorId) const
{
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "SELECT d.id doctor_id, d.department_id, d.specialization, "
        "d.consultation_fee, d.phone, d.is_active, u.name, u.email, u.password_hash "
        "FROM doctors d JOIN users u ON u.id = d.user_id "
        "WHERE d.id = :id");
    query.bindValue(":id", doctorId);
    if (!query.exec() || !query.next()) {
        return std::nullopt;
    }
    return mapDoctor(query);
}

std::vector<Doctor> DoctorRepository::list(bool activeOnly) const
{
    std::vector<Doctor> doctors;
    QSqlQuery query(DatabaseManager::database());
    QString sql =
        "SELECT d.id doctor_id, d.department_id, d.specialization, "
        "d.consultation_fee, d.phone, d.is_active, u.name, u.email, u.password_hash "
        "FROM doctors d JOIN users u ON u.id = d.user_id ";
    if (activeOnly) {
        sql += "WHERE d.is_active = 1 ";
    }
    sql += "ORDER BY u.name";
    if (!query.exec(sql)) {
        return doctors;
    }
    while (query.next()) {
        if (auto doctor = mapDoctor(query)) {
            doctors.push_back(*doctor);
        }
    }
    return doctors;
}

std::vector<Doctor> DoctorRepository::search(const QString &text) const
{
    std::vector<Doctor> doctors;
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "SELECT d.id doctor_id, d.department_id, d.specialization, "
        "d.consultation_fee, d.phone, d.is_active, u.name, u.email, u.password_hash "
        "FROM doctors d JOIN users u ON u.id = d.user_id "
        "WHERE d.is_active = 1 AND "
        "(LOWER(u.name) LIKE :text OR LOWER(d.specialization) LIKE :text "
        "OR LOWER(u.email) LIKE :text) ORDER BY u.name");
    query.bindValue(":text", "%" + text.trimmed().toLower() + "%");
    if (!query.exec()) {
        return doctors;
    }
    while (query.next()) {
        if (auto doctor = mapDoctor(query)) {
            doctors.push_back(*doctor);
        }
    }
    return doctors;
}

bool DoctorRepository::insert(Doctor &doctor) const
{
    QSqlDatabase database = DatabaseManager::database();
    if (!database.transaction()) {
        return false;
    }

    QSqlQuery userQuery(database);
    userQuery.prepare(
        "INSERT INTO users(name, email, password_hash, role, is_active) "
        "VALUES (:name, :email, :passwordHash, 'Doctor', :isActive)");
    userQuery.bindValue(":name", doctor.name().trimmed());
    userQuery.bindValue(":email", doctor.email().trimmed().toLower());
    userQuery.bindValue(":passwordHash", doctor.passwordHash());
    userQuery.bindValue(":isActive", doctor.isActive() ? 1 : 0);
    if (!userQuery.exec()) {
        database.rollback();
        return false;
    }
    const int userId = userQuery.lastInsertId().toInt();

    QSqlQuery doctorQuery(database);
    doctorQuery.prepare(
        "INSERT INTO doctors(user_id, department_id, specialization, "
        "consultation_fee, phone, is_active) "
        "VALUES (:userId, :departmentId, :specialization, :fee, :phone, :isActive)");
    doctorQuery.bindValue(":userId", userId);
    doctorQuery.bindValue(":departmentId", doctor.departmentId());
    doctorQuery.bindValue(":specialization", doctor.specialization().trimmed());
    doctorQuery.bindValue(":fee", doctor.consultationFee());
    doctorQuery.bindValue(":phone", doctor.phone());
    doctorQuery.bindValue(":isActive", doctor.isActive() ? 1 : 0);
    if (!doctorQuery.exec()) {
        database.rollback();
        return false;
    }
    doctor.setId(doctorQuery.lastInsertId().toInt());
    return database.commit();
}

bool DoctorRepository::update(const Doctor &doctor) const
{
    QSqlDatabase database = DatabaseManager::database();
    if (!database.transaction()) {
        return false;
    }
    QSqlQuery links(database);
    links.prepare("SELECT user_id FROM doctors WHERE id = :id");
    links.bindValue(":id", doctor.id());
    if (!links.exec() || !links.next()) {
        database.rollback();
        return false;
    }
    const int userId = links.value("user_id").toInt();

    QSqlQuery userQuery(database);
    userQuery.prepare(
        "UPDATE users SET name = :name, email = :email, is_active = :active, "
        "updated_at = datetime('now') WHERE id = :id");
    userQuery.bindValue(":name", doctor.name().trimmed());
    userQuery.bindValue(":email", doctor.email().trimmed().toLower());
    userQuery.bindValue(":active", doctor.isActive() ? 1 : 0);
    userQuery.bindValue(":id", userId);

    QSqlQuery doctorQuery(database);
    doctorQuery.prepare(
        "UPDATE doctors SET department_id = :departmentId, specialization = :specialization, "
        "consultation_fee = :fee, phone = :phone, is_active = :active WHERE id = :id");
    doctorQuery.bindValue(":departmentId", doctor.departmentId());
    doctorQuery.bindValue(":specialization", doctor.specialization().trimmed());
    doctorQuery.bindValue(":fee", doctor.consultationFee());
    doctorQuery.bindValue(":phone", doctor.phone());
    doctorQuery.bindValue(":active", doctor.isActive() ? 1 : 0);
    doctorQuery.bindValue(":id", doctor.id());
    if (!userQuery.exec() || !doctorQuery.exec()) {
        database.rollback();
        return false;
    }
    return database.commit();
}

bool DoctorRepository::deactivate(int doctorId) const
{
    QSqlDatabase database = DatabaseManager::database();
    if (!database.transaction()) {
        return false;
    }
    QSqlQuery links(database);
    links.prepare("SELECT user_id FROM doctors WHERE id = :id");
    links.bindValue(":id", doctorId);
    if (!links.exec() || !links.next()) {
        database.rollback();
        return false;
    }
    const int userId = links.value("user_id").toInt();
    QSqlQuery doctorQuery(database);
    doctorQuery.prepare("UPDATE doctors SET is_active = 0 WHERE id = :id");
    doctorQuery.bindValue(":id", doctorId);
    QSqlQuery userQuery(database);
    userQuery.prepare("UPDATE users SET is_active = 0 WHERE id = :id");
    userQuery.bindValue(":id", userId);
    if (!doctorQuery.exec() || !userQuery.exec()) {
        database.rollback();
        return false;
    }
    return database.commit();
}
