#include "Billing.h"

#include <algorithm>

Billing::Billing() = default;

int Billing::id() const { return id_; }
int Billing::appointmentId() const { return appointmentId_; }
double Billing::totalAmount() const { return totalAmount_; }
PaymentStatus Billing::paymentStatus() const { return paymentStatus_; }

void Billing::setId(int id) { id_ = id; }
void Billing::setAppointmentId(int appointmentId) { appointmentId_ = appointmentId; }
void Billing::setTotalAmount(double totalAmount) { totalAmount_ = std::max(0.0, totalAmount); }
void Billing::setPaymentStatus(PaymentStatus status) { paymentStatus_ = status; }

double Billing::calculateTotal(double consultationFee) const
{
    return std::max(0.0, consultationFee);
}

bool Billing::recordPayment(double amount)
{
    if (amount <= 0.0 || paymentStatus_ == PaymentStatus::Refunded) {
        return false;
    }
    paymentStatus_ = amount >= totalAmount_ ? PaymentStatus::Paid : PaymentStatus::PartiallyPaid;
    return true;
}

bool Billing::validate() const
{
    return appointmentId_ > 0 && totalAmount_ >= 0.0;
}

QString Billing::statusToString(PaymentStatus status)
{
    switch (status) {
    case PaymentStatus::Unpaid: return QStringLiteral("Unpaid");
    case PaymentStatus::PartiallyPaid: return QStringLiteral("PartiallyPaid");
    case PaymentStatus::Paid: return QStringLiteral("Paid");
    case PaymentStatus::Refunded: return QStringLiteral("Refunded");
    }
    return QString();
}

bool Billing::stringToStatus(const QString &value, PaymentStatus &status)
{
    const QString normalized = value.trimmed().toLower();
    if (normalized == QStringLiteral("unpaid")) status = PaymentStatus::Unpaid;
    else if (normalized == QStringLiteral("partiallypaid")) status = PaymentStatus::PartiallyPaid;
    else if (normalized == QStringLiteral("paid")) status = PaymentStatus::Paid;
    else if (normalized == QStringLiteral("refunded")) status = PaymentStatus::Refunded;
    else return false;
    return true;
}
