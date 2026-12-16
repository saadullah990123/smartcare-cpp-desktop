#pragma once

#include <QWidget>

class QTableWidget;
class QLabel;

class ReportPage : public QWidget
{
    Q_OBJECT
public:
    explicit ReportPage(QWidget *parent = nullptr);

private slots:
    void refresh();

private:
    QLabel *doctorsValue = nullptr;
    QLabel *patientsValue = nullptr;
    QLabel *appointmentsValue = nullptr;
    QLabel *pendingValue = nullptr;
    QLabel *revenueValue = nullptr;
    QTableWidget *statusTable = nullptr;
    QTableWidget *revenueTable = nullptr;
};
