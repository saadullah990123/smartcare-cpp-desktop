#pragma once

#include <QString>

enum class PaymentStatus
{
    Unpaid,
    PartiallyPaid,
    Paid,
    Refunded
};

class Billing
{
public:
    Billing();

    int id() const;
    int appointmentId() const;
    double totalAmount() const;
    PaymentStatus paymentStatus() const;

    void setId(int id);
    void setAppointmentId(int appointmentId);
    void setTotalAmount(double totalAmount);
    void setPaymentStatus(PaymentStatus status);

    double calculateTotal(double consultationFee) const;
    bool recordPayment(double amount);
    bool validate() const;

    static QString statusToString(PaymentStatus status);
    static bool stringToStatus(const QString &value, PaymentStatus &status);

private:
    int id_ = 0;
    int appointmentId_ = 0;
    double totalAmount_ = 0.0;
    PaymentStatus paymentStatus_ = PaymentStatus::Unpaid;
};
