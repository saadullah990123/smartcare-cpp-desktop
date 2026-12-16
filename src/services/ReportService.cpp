#include "ReportService.h"
#include "../database/DatabaseManager.h"

#include <QSqlQuery>

int ReportService::totalDoctors() const
{
    QSqlQuery query(DatabaseManager::database());
    if (!query.exec("SELECT COUNT(*) FROM doctors WHERE is_active = 1")
        || !query.next()) {
        return 0;
    }
    return query.value(0).toInt();
}

int ReportService::totalPatients() const
{
    QSqlQuery query(DatabaseManager::database());
    if (!query.exec(
            "SELECT COUNT(*) FROM patients p "
            "JOIN users u ON u.id = p.user_id WHERE u.is_active = 1")
        || !query.next()) {
        return 0;
    }
    return query.value(0).toInt();
}

int ReportService::totalAppointments() const
{
    QSqlQuery query(DatabaseManager::database());
    if (!query.exec("SELECT COUNT(*) FROM appointments") || !query.next()) {
        return 0;
    }
    return query.value(0).toInt();
}

int ReportService::pendingAppointments() const
{
    QSqlQuery query(DatabaseManager::database());
    if (!query.exec(
            "SELECT COUNT(*) FROM appointments WHERE status = 'Pending'")
        || !query.next()) {
        return 0;
    }
    return query.value(0).toInt();
}

double ReportService::totalRevenue() const
{
    QSqlQuery query(DatabaseManager::database());
    if (!query.exec(
            "SELECT COALESCE(SUM(amount), 0) FROM payments")
        || !query.next()) {
        return 0.0;
    }
    return query.value(0).toDouble();
}

QMap<QString, int> ReportService::appointmentStatusCounts() const
{
    QMap<QString, int> counts;
    QSqlQuery query(DatabaseManager::database());
    if (!query.exec(
            "SELECT status, COUNT(*) FROM appointments "
            "GROUP BY status")) {
        return counts;
    }
    while (query.next()) {
        counts.insert(query.value(0).toString(), query.value(1).toInt());
    }
    return counts;
}

QMap<QString, double> ReportService::revenueByMonth() const
{
    QMap<QString, double> revenue;
    QSqlQuery query(DatabaseManager::database());
    if (!query.exec(
            "SELECT substr(payment_date, 1, 7), SUM(amount) "
            "FROM payments GROUP BY substr(payment_date, 1, 7) "
            "ORDER BY 1")) {
        return revenue;
    }
    while (query.next()) {
        revenue.insert(query.value(0).toString(), query.value(1).toDouble());
    }
    return revenue;
}
