#pragma once

#include "../models/Billing.h"

#include <optional>
#include <vector>

class BillingRepository
{
public:
    std::optional<Billing> findById(int id) const;
    std::optional<Billing> findByAppointmentId(int appointmentId) const;
    std::vector<Billing> list() const;
    bool generate(Billing &bill) const;
    bool recordPayment(int billId, double amount,
                       const QString &method, const QString &reference) const;
};
