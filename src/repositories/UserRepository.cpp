#include "UserRepository.h"
#include "../database/DatabaseManager.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

namespace
{
std::optional<User> mapUser(const QSqlQuery &query)
{
    UserRole role;
    if (!User::stringToRole(query.value("role").toString(), role)) {
        return std::nullopt;
    }
    User user(
        query.value("id").toInt(),
        query.value("name").toString(),
        query.value("email").toString(),
        query.value("password_hash").toString(),
        role,
        query.value("is_active").toInt() == 1);
    return user;
}
}

std::optional<User> UserRepository::findById(int id) const
{
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "SELECT id, name, email, password_hash, role, is_active "
        "FROM users WHERE id = :id");
    query.bindValue(":id", id);
    if (!query.exec() || !query.next()) {
        return std::nullopt;
    }
    return mapUser(query);
}

std::optional<User> UserRepository::findByEmail(const QString &email) const
{
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "SELECT id, name, email, password_hash, role, is_active "
        "FROM users WHERE email = :email");
    query.bindValue(":email", email.trimmed().toLower());
    if (!query.exec() || !query.next()) {
        return std::nullopt;
    }
    return mapUser(query);
}

std::vector<User> UserRepository::list() const
{
    std::vector<User> users;
    QSqlQuery query(DatabaseManager::database());
    if (!query.exec(
            "SELECT id, name, email, password_hash, role, is_active "
            "FROM users ORDER BY name")) {
        return users;
    }
    while (query.next()) {
        if (auto user = mapUser(query)) {
            users.push_back(*user);
        }
    }
    return users;
}

bool UserRepository::insert(User &user) const
{
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "INSERT INTO users(name, email, password_hash, role, is_active) "
        "VALUES (:name, :email, :passwordHash, :role, :isActive)");
    query.bindValue(":name", user.name().trimmed());
    query.bindValue(":email", user.email().trimmed().toLower());
    query.bindValue(":passwordHash", user.passwordHash());
    query.bindValue(":role", User::roleToString(user.role()));
    query.bindValue(":isActive", user.isActive() ? 1 : 0);
    if (!query.exec()) {
        return false;
    }
    user.setId(query.lastInsertId().toInt());
    return true;
}

bool UserRepository::updateProfile(const User &user) const
{
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "UPDATE users SET name = :name, email = :email, "
        "is_active = :isActive, updated_at = datetime('now') WHERE id = :id");
    query.bindValue(":name", user.name().trimmed());
    query.bindValue(":email", user.email().trimmed().toLower());
    query.bindValue(":isActive", user.isActive() ? 1 : 0);
    query.bindValue(":id", user.id());
    return query.exec() && query.numRowsAffected() == 1;
}

bool UserRepository::deactivate(int id) const
{
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "UPDATE users SET is_active = 0, updated_at = datetime('now') "
        "WHERE id = :id");
    query.bindValue(":id", id);
    return query.exec() && query.numRowsAffected() == 1;
}
