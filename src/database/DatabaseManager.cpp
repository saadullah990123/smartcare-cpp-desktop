#include "DatabaseManager.h"

#include <QDir>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QStandardPaths>

namespace
{
constexpr const char *CONNECTION_NAME = "smartcare";

bool executeSchemaStatement(const QString &statement)
{
    QSqlQuery query(QSqlDatabase::database(CONNECTION_NAME));
    if (!query.exec(statement)) {
        return false;
    }
    return true;
}
}

QString DatabaseManager::databasePath()
{
    const QString dataDirectory =
        QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dataDirectory);
    return QDir(dataDirectory).filePath(QStringLiteral("smartcare.db"));
}

bool DatabaseManager::connect()
{
    if (QSqlDatabase::contains(CONNECTION_NAME)) {
        QSqlDatabase existing = QSqlDatabase::database(CONNECTION_NAME);
        return existing.isOpen() || existing.open();
    }

    QSqlDatabase database = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), CONNECTION_NAME);
    database.setDatabaseName(databasePath());

    if (!database.open()) {
        return false;
    }

    QSqlQuery foreignKeys(database);
    if (!foreignKeys.exec(QStringLiteral("PRAGMA foreign_keys = ON"))) {
        return false;
    }

    return true;
}

bool DatabaseManager::initializeDatabase()
{
    if (!connect()) {
        return false;
    }

    QSqlDatabase database = QSqlDatabase::database(CONNECTION_NAME);
    if (!database.transaction()) {
        return false;
    }

    const QStringList statements = {
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS users ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "name TEXT NOT NULL,"
            "email TEXT NOT NULL UNIQUE,"
            "password_hash TEXT NOT NULL,"
            "role TEXT NOT NULL CHECK(role IN ('Admin','Doctor','Patient')),"
            "is_active INTEGER NOT NULL DEFAULT 1 CHECK(is_active IN (0,1)),"
            "created_at TEXT NOT NULL DEFAULT (datetime('now')),"
            "updated_at TEXT NOT NULL DEFAULT (datetime('now'))"
            ")"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS departments ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "name TEXT NOT NULL UNIQUE,"
            "description TEXT NOT NULL DEFAULT '',"
            "is_active INTEGER NOT NULL DEFAULT 1 CHECK(is_active IN (0,1))"
            ")"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS doctors ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "user_id INTEGER NOT NULL UNIQUE,"
            "department_id INTEGER NOT NULL,"
            "specialization TEXT NOT NULL,"
            "phone TEXT NOT NULL DEFAULT '',"
            "consultation_fee REAL NOT NULL CHECK(consultation_fee >= 0),"
            "is_active INTEGER NOT NULL DEFAULT 1 CHECK(is_active IN (0,1)),"
            "FOREIGN KEY(user_id) REFERENCES users(id),"
            "FOREIGN KEY(department_id) REFERENCES departments(id)"
            ")"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS patients ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "user_id INTEGER NOT NULL UNIQUE,"
            "phone TEXT NOT NULL,"
            "address TEXT NOT NULL DEFAULT '',"
            "date_of_birth TEXT,"
            "gender TEXT,"
            "FOREIGN KEY(user_id) REFERENCES users(id)"
            ")"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS schedules ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "doctor_id INTEGER NOT NULL,"
            "date TEXT NOT NULL,"
            "start_time TEXT NOT NULL,"
            "end_time TEXT NOT NULL,"
            "slot_duration_minutes INTEGER NOT NULL CHECK(slot_duration_minutes > 0),"
            "is_active INTEGER NOT NULL DEFAULT 1 CHECK(is_active IN (0,1)),"
            "FOREIGN KEY(doctor_id) REFERENCES doctors(id)"
            ")"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS appointments ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "patient_id INTEGER NOT NULL,"
            "doctor_id INTEGER NOT NULL,"
            "department_id INTEGER NOT NULL,"
            "appointment_date TEXT NOT NULL,"
            "appointment_time TEXT NOT NULL,"
            "status TEXT NOT NULL CHECK(status IN "
            "('Pending','Confirmed','Cancelled','Completed','NoShow')),"
            "token_number INTEGER NOT NULL,"
            "queue_status INTEGER NOT NULL DEFAULT 0,"
            "created_at TEXT NOT NULL DEFAULT (datetime('now')),"
            "updated_at TEXT NOT NULL DEFAULT (datetime('now')),"
            "FOREIGN KEY(patient_id) REFERENCES patients(id),"
            "FOREIGN KEY(doctor_id) REFERENCES doctors(id),"
            "FOREIGN KEY(department_id) REFERENCES departments(id)"
            ")"),
        QStringLiteral(
            "CREATE UNIQUE INDEX IF NOT EXISTS idx_active_appointment_slot "
            "ON appointments(doctor_id, appointment_date, appointment_time) "
            "WHERE status IN ('Pending','Confirmed')"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS medical_records ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "patient_id INTEGER NOT NULL,"
            "doctor_id INTEGER NOT NULL,"
            "appointment_id INTEGER,"
            "visit_date TEXT NOT NULL,"
            "notes TEXT NOT NULL,"
            "created_at TEXT NOT NULL DEFAULT (datetime('now')),"
            "updated_at TEXT NOT NULL DEFAULT (datetime('now')),"
            "FOREIGN KEY(patient_id) REFERENCES patients(id),"
            "FOREIGN KEY(doctor_id) REFERENCES doctors(id),"
            "FOREIGN KEY(appointment_id) REFERENCES appointments(id)"
            ")"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS bills ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "appointment_id INTEGER NOT NULL UNIQUE,"
            "total_amount REAL NOT NULL CHECK(total_amount >= 0),"
            "payment_status TEXT NOT NULL CHECK(payment_status IN "
            "('Unpaid','PartiallyPaid','Paid','Refunded')),"
            "created_at TEXT NOT NULL DEFAULT (datetime('now')),"
            "updated_at TEXT NOT NULL DEFAULT (datetime('now')),"
            "FOREIGN KEY(appointment_id) REFERENCES appointments(id)"
            ")"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS payments ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "bill_id INTEGER NOT NULL,"
            "amount REAL NOT NULL CHECK(amount >= 0),"
            "payment_method TEXT NOT NULL,"
            "payment_date TEXT NOT NULL DEFAULT (datetime('now')),"
            "reference TEXT,"
            "FOREIGN KEY(bill_id) REFERENCES bills(id)"
            ")")
    };

    for (const QString &statement : statements) {
        if (!executeSchemaStatement(statement)) {
            database.rollback();
            return false;
        }
    }

    bool hasDoctorPhoneColumn = false;
    QSqlQuery doctorColumns(database);
    if (doctorColumns.exec(QStringLiteral("PRAGMA table_info(doctors)"))) {
        while (doctorColumns.next()) {
            if (doctorColumns.value(1).toString().compare(
                    QStringLiteral("phone"), Qt::CaseInsensitive) == 0) {
                hasDoctorPhoneColumn = true;
                break;
            }
        }
    }
    if (!hasDoctorPhoneColumn
        && !executeSchemaStatement(
            QStringLiteral("ALTER TABLE doctors "
                           "ADD COLUMN phone TEXT NOT NULL DEFAULT ''"))) {
        database.rollback();
        return false;
    }

    return database.commit();
}

void DatabaseManager::close()
{
    if (QSqlDatabase::contains(CONNECTION_NAME)) {
        {
            QSqlDatabase database = QSqlDatabase::database(CONNECTION_NAME);
            if (database.isOpen()) {
                database.close();
            }
        }
        QSqlDatabase::removeDatabase(CONNECTION_NAME);
    }
}

QSqlDatabase DatabaseManager::database()
{
    if (!QSqlDatabase::contains(CONNECTION_NAME)) {
        return QSqlDatabase();
    }
    return QSqlDatabase::database(CONNECTION_NAME);
}
