#pragma once

#include <QWidget>

class QTableWidget;

class AppointmentManagement : public QWidget
{
    Q_OBJECT
public:
    explicit AppointmentManagement(QWidget *parent = nullptr);

private slots:
    void refresh();
    void addAppointment();
    void updateStatus();
    void reschedule();
    void cancelAppointment();

private:
    QTableWidget *table = nullptr;
};
