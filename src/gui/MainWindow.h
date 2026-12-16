#pragma once

#include <QMainWindow>

class QLabel;
class DepartmentManagement;
class DoctorManagement;
class PatientManagement;
class AppointmentManagement;
class ScheduleManagement;
class QueueManagement;
class MedicalRecordPage;
class BillingPage;
class ReportPage;
class QListWidget;
class QStackedWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QLabel *statusLabel = nullptr;
    QListWidget *navigation = nullptr;
    QStackedWidget *pages = nullptr;
    DepartmentManagement *departmentPage = nullptr;
    DoctorManagement *doctorPage = nullptr;
    PatientManagement *patientPage = nullptr;
    AppointmentManagement *appointmentPage = nullptr;
    ScheduleManagement *schedulePage = nullptr;
    QueueManagement *queuePage = nullptr;
    MedicalRecordPage *medicalRecordPage = nullptr;
    BillingPage *billingPage = nullptr;
    ReportPage *reportPage = nullptr;
};
