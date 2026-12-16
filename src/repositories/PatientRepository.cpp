#include "PatientRepository.h"
#include "../database/DatabaseManager.h"

#include <QSqlQuery>
#include <QVariant>

namespace
{
std::optional<Patient> mapPatient(const QSqlQuery &query)
{
    Patient patient;
    patient.setId(query.value("patient_id").toInt());
    patient.setName(query.value("name").toString());
    patient.setEmail(query.value("email").toString());
    patient.setPasswordHash(query.value("password_hash").toString());
    patient.setActive(query.value("is_active").toInt() == 1);
    patient.setPhone(query.value("phone").toString());
    patient.setAddress(query.value("address").toString());
    patient.setDateOfBirth(QDate::fromString(query.value("date_of_birth").toString(), Qt::ISODate));
    patient.setGender(query.value("gender").toString());
    return patient;
}
}

std::optional<Patient> PatientRepository::findById(int patientId) const
{
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "SELECT p.id patient_id, p.phone, p.address, p.date_of_birth, p.gender, "
        "u.name, u.email, u.password_hash, u.is_active "
        "FROM patients p JOIN users u ON u.id = p.user_id WHERE p.id = :id");
    query.bindValue(":id", patientId);
    if (!query.exec() || !query.next()) {
        return std::nullopt;
    }
    return mapPatient(query);
}

std::vector<Patient> PatientRepository::list(bool activeOnly) const
{
    std::vector<Patient> patients;
    QSqlQuery query(DatabaseManager::database());
    QString sql =
        "SELECT p.id patient_id, p.phone, p.address, p.date_of_birth, p.gender, "
        "u.name, u.email, u.password_hash, u.is_active "
        "FROM patients p JOIN users u ON u.id = p.user_id ";
    if (activeOnly) {
        sql += "WHERE u.is_active = 1 ";
    }
    sql += "ORDER BY u.name";
    if (!query.exec(sql)) {
        return patients;
    }
    while (query.next()) {
        if (auto patient = mapPatient(query)) {
            patients.push_back(*patient);
        }
    }
    return patients;
}

std::vector<Patient> PatientRepository::search(const QString &text) const
{
    std::vector<Patient> patients;
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "SELECT p.id patient_id, p.phone, p.address, p.date_of_birth, p.gender, "
        "u.name, u.email, u.password_hash, u.is_active "
        "FROM patients p JOIN users u ON u.id = p.user_id "
        "WHERE u.is_active = 1 AND "
        "(LOWER(u.name) LIKE :text OR LOWER(u.email) LIKE :text "
        "OR LOWER(p.phone) LIKE :text) ORDER BY u.name");
    query.bindValue(":text", "%" + text.trimmed().toLower() + "%");
    if (!query.exec()) {
        return patients;
    }
    while (query.next()) {
        if (auto patient = mapPatient(query)) {
            patients.push_back(*patient);
        }
    }
    return patients;
}

bool PatientRepository::insert(Patient &patient) const
{
    QSqlDatabase database = DatabaseManager::database();
    if (!database.transaction()) {
        return false;
    }
    QSqlQuery userQuery(database);
    userQuery.prepare(
        "INSERT INTO users(name, email, password_hash, role, is_active) "
        "VALUES (:name, :email, :passwordHash, 'Patient', :active)");
    userQuery.bindValue(":name", patient.name().trimmed());
    userQuery.bindValue(":email", patient.email().trimmed().toLower());
    userQuery.bindValue(":passwordHash", patient.passwordHash());
    userQuery.bindValue(":active", patient.isActive() ? 1 : 0);
    if (!userQuery.exec()) {
        database.rollback();
        return false;
    }
    const int userId = userQuery.lastInsertId().toInt();
    QSqlQuery patientQuery(database);
    patientQuery.prepare(
        "INSERT INTO patients(user_id, phone, address, date_of_birth, gender) "
        "VALUES (:userId, :phone, :address, :dob, :gender)");
    patientQuery.bindValue(":userId", userId);
    patientQuery.bindValue(":phone", patient.phone());
    patientQuery.bindValue(":address", patient.address());
    patientQuery.bindValue(":dob",
                           patient.dateOfBirth().isValid()
                               ? patient.dateOfBirth().toString(Qt::ISODate)
                               : QVariant());
    patientQuery.bindValue(":gender", patient.gender());
    if (!patientQuery.exec()) {
        database.rollback();
        return false;
    }
    patient.setId(patientQuery.lastInsertId().toInt());
    return database.commit();
}

bool PatientRepository::update(const Patient &patient) const
{
    QSqlDatabase database = DatabaseManager::database();
    if (!database.transaction()) {
        return false;
    }
    QSqlQuery link(database);
    link.prepare("SELECT user_id FROM patients WHERE id = :id");
    link.bindValue(":id", patient.id());
    if (!link.exec() || !link.next()) {
        database.rollback();
        return false;
    }
    const int userId = link.value("user_id").toInt();
    QSqlQuery userQuery(database);
    userQuery.prepare(
        "UPDATE users SET name = :name, email = :email, is_active = :active, "
        "updated_at = datetime('now') WHERE id = :id");
    userQuery.bindValue(":name", patient.name().trimmed());
    userQuery.bindValue(":email", patient.email().trimmed().toLower());
    userQuery.bindValue(":active", patient.isActive() ? 1 : 0);
    userQuery.bindValue(":id", userId);
    QSqlQuery patientQuery(database);
    patientQuery.prepare(
        "UPDATE patients SET phone = :phone, address = :address, "
        "date_of_birth = :dob, gender = :gender WHERE id = :id");
    patientQuery.bindValue(":phone", patient.phone());
    patientQuery.bindValue(":address", patient.address());
    patientQuery.bindValue(":dob",
                           patient.dateOfBirth().isValid()
                               ? patient.dateOfBirth().toString(Qt::ISODate)
                               : QVariant());
    patientQuery.bindValue(":gender", patient.gender());
    patientQuery.bindValue(":id", patient.id());
    if (!userQuery.exec() || !patientQuery.exec()) {
        database.rollback();
        return false;
    }
    return database.commit();
}

bool PatientRepository::deactivate(int patientId) const
{
    QSqlDatabase database = DatabaseManager::database();
    if (!database.transaction()) {
        return false;
    }
    QSqlQuery link(database);
    link.prepare("SELECT user_id FROM patients WHERE id = :id");
    link.bindValue(":id", patientId);
    if (!link.exec() || !link.next()) {
        database.rollback();
        return false;
    }
    const int userId = link.value("user_id").toInt();
    QSqlQuery patientQuery(database);
    patientQuery.prepare("UPDATE users SET is_active = 0 WHERE id = :id");
    patientQuery.bindValue(":id", userId);
    if (!patientQuery.exec()) {
        database.rollback();
        return false;
    }
    return database.commit();
}
