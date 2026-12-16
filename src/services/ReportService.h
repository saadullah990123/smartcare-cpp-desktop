#pragma once

#include <QMap>
#include <QString>

class ReportService
{
public:
    int totalDoctors() const;
    int totalPatients() const;
    int totalAppointments() const;
    int pendingAppointments() const;
    double totalRevenue() const;
    QMap<QString, int> appointmentStatusCounts() const;
    QMap<QString, double> revenueByMonth() const;
};
