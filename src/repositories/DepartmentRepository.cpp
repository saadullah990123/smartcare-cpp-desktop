#include "DepartmentRepository.h"
#include "../database/DatabaseManager.h"

#include <QSqlQuery>

namespace
{
std::optional<Department> mapDepartment(const QSqlQuery &query)
{
    return Department(
        query.value("id").toInt(),
        query.value("name").toString(),
        query.value("description").toString(),
        query.value("is_active").toInt() == 1);
}
}

std::optional<Department> DepartmentRepository::findById(int id) const
{
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "SELECT id, name, description, is_active FROM departments WHERE id = :id");
    query.bindValue(":id", id);
    if (!query.exec() || !query.next()) {
        return std::nullopt;
    }
    return mapDepartment(query);
}

std::vector<Department> DepartmentRepository::list(bool activeOnly) const
{
    std::vector<Department> departments;
    QSqlQuery query(DatabaseManager::database());
    const QString sql = activeOnly
        ? "SELECT id, name, description, is_active FROM departments "
          "WHERE is_active = 1 ORDER BY name"
        : "SELECT id, name, description, is_active FROM departments ORDER BY name";
    if (!query.exec(sql)) {
        return departments;
    }
    while (query.next()) {
        if (auto department = mapDepartment(query)) {
            departments.push_back(*department);
        }
    }
    return departments;
}

bool DepartmentRepository::insert(Department &department) const
{
    if (!department.validate()) {
        return false;
    }
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "INSERT INTO departments(name, description, is_active) "
        "VALUES (:name, :description, :isActive)");
    query.bindValue(":name", department.name());
    query.bindValue(":description", department.description());
    query.bindValue(":isActive", department.isActive() ? 1 : 0);
    if (!query.exec()) {
        return false;
    }
    department.setId(query.lastInsertId().toInt());
    return true;
}

bool DepartmentRepository::update(const Department &department) const
{
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "UPDATE departments SET name = :name, description = :description, "
        "is_active = :isActive WHERE id = :id");
    query.bindValue(":name", department.name());
    query.bindValue(":description", department.description());
    query.bindValue(":isActive", department.isActive() ? 1 : 0);
    query.bindValue(":id", department.id());
    return query.exec() && query.numRowsAffected() == 1;
}

bool DepartmentRepository::deactivate(int id) const
{
    QSqlQuery query(DatabaseManager::database());
    query.prepare("UPDATE departments SET is_active = 0 WHERE id = :id");
    query.bindValue(":id", id);
    return query.exec() && query.numRowsAffected() == 1;
}
