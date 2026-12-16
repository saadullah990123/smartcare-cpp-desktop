#include "BillingRepository.h"
#include "../database/DatabaseManager.h"

#include <QSqlQuery>

namespace
{
std::optional<Billing> mapBill(const QSqlQuery &query)
{
    Billing bill;
    bill.setId(query.value("id").toInt());
    bill.setAppointmentId(query.value("appointment_id").toInt());
    bill.setTotalAmount(query.value("total_amount").toDouble());
    PaymentStatus status;
    if (!Billing::stringToStatus(query.value("payment_status").toString(), status)) {
        return std::nullopt;
    }
    bill.setPaymentStatus(status);
    return bill;
}
}

std::optional<Billing> BillingRepository::findById(int id) const
{
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "SELECT id, appointment_id, total_amount, payment_status "
        "FROM bills WHERE id = :id");
    query.bindValue(":id", id);
    if (!query.exec() || !query.next()) {
        return std::nullopt;
    }
    return mapBill(query);
}

std::optional<Billing> BillingRepository::findByAppointmentId(int appointmentId) const
{
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "SELECT id, appointment_id, total_amount, payment_status "
        "FROM bills WHERE appointment_id = :appointmentId");
    query.bindValue(":appointmentId", appointmentId);
    if (!query.exec() || !query.next()) {
        return std::nullopt;
    }
    return mapBill(query);
}

std::vector<Billing> BillingRepository::list() const
{
    std::vector<Billing> bills;
    QSqlQuery query(DatabaseManager::database());
    if (!query.exec(
            "SELECT id, appointment_id, total_amount, payment_status "
            "FROM bills ORDER BY id DESC")) {
        return bills;
    }
    while (query.next()) {
        if (auto bill = mapBill(query)) {
            bills.push_back(*bill);
        }
    }
    return bills;
}

bool BillingRepository::generate(Billing &bill) const
{
    if (!bill.validate()) {
        return false;
    }
    QSqlQuery query(DatabaseManager::database());
    query.prepare(
        "INSERT INTO bills(appointment_id, total_amount, payment_status) "
        "VALUES (:appointmentId, :amount, :status)");
    query.bindValue(":appointmentId", bill.appointmentId());
    query.bindValue(":amount", bill.totalAmount());
    query.bindValue(":status", Billing::statusToString(bill.paymentStatus()));
    if (!query.exec()) {
        return false;
    }
    bill.setId(query.lastInsertId().toInt());
    return true;
}

bool BillingRepository::recordPayment(int billId, double amount,
                                      const QString &method,
                                      const QString &reference) const
{
    if (amount <= 0.0) {
        return false;
    }
    QSqlDatabase database = DatabaseManager::database();
    if (!database.transaction()) {
        return false;
    }
    QSqlQuery payment(database);
    payment.prepare(
        "INSERT INTO payments(bill_id, amount, payment_method, reference) "
        "VALUES (:billId, :amount, :method, :reference)");
    payment.bindValue(":billId", billId);
    payment.bindValue(":amount", amount);
    payment.bindValue(":method", method.trimmed());
    payment.bindValue(":reference", reference.trimmed());
    if (!payment.exec()) {
        database.rollback();
        return false;
    }

    QSqlQuery totals(database);
    totals.prepare(
        "SELECT b.total_amount, COALESCE(SUM(p.amount), 0) paid "
        "FROM bills b LEFT JOIN payments p ON p.bill_id = b.id "
        "WHERE b.id = :billId GROUP BY b.id");
    totals.bindValue(":billId", billId);
    if (!totals.exec() || !totals.next()) {
        database.rollback();
        return false;
    }
    const double total = totals.value("total_amount").toDouble();
    const double paid = totals.value("paid").toDouble();
    const QString status = paid >= total ? "Paid" : "PartiallyPaid";

    QSqlQuery update(database);
    update.prepare(
        "UPDATE bills SET payment_status = :status, updated_at = datetime('now') "
        "WHERE id = :billId");
    update.bindValue(":status", status);
    update.bindValue(":billId", billId);
    if (!update.exec()) {
        database.rollback();
        return false;
    }
    return database.commit();
}
