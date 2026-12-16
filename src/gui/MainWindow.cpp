#include "MainWindow.h"
#include "../database/DatabaseManager.h"
#include "DepartmentManagement.h"
#include "DoctorManagement.h"
#include "PatientManagement.h"
#include "AppointmentManagement.h"
#include "ScheduleManagement.h"
#include "QueueManagement.h"
#include "MedicalRecordPage.h"
#include "BillingPage.h"
#include "ReportPage.h"

#include <QApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QMessageBox>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("SmartCare"));

    auto *central = new QWidget(this);
    auto *root = new QHBoxLayout(central);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    navigation = new QListWidget(central);
    navigation->setFixedWidth(220);
    navigation->addItem(QStringLiteral("Departments"));
    navigation->addItem(QStringLiteral("Doctors"));
    navigation->addItem(QStringLiteral("Patients"));
    navigation->addItem(QStringLiteral("Appointments"));
    navigation->addItem(QStringLiteral("Schedules"));
    navigation->addItem(QStringLiteral("Reception Queue"));
    navigation->addItem(QStringLiteral("Medical Records"));
    navigation->addItem(QStringLiteral("Billing"));
    navigation->addItem(QStringLiteral("Reports"));
    navigation->setCurrentRow(0);
    root->addWidget(navigation);

    pages = new QStackedWidget(central);
    departmentPage = new DepartmentManagement(pages);
    doctorPage = new DoctorManagement(pages);
    patientPage = new PatientManagement(pages);
    appointmentPage = new AppointmentManagement(pages);
    schedulePage = new ScheduleManagement(pages);
    queuePage = new QueueManagement(pages);
    medicalRecordPage = new MedicalRecordPage(pages);
    billingPage = new BillingPage(pages);
    reportPage = new ReportPage(pages);
    pages->addWidget(departmentPage);
    pages->addWidget(doctorPage);
    pages->addWidget(patientPage);
    pages->addWidget(appointmentPage);
    pages->addWidget(schedulePage);
    pages->addWidget(queuePage);
    pages->addWidget(medicalRecordPage);
    pages->addWidget(billingPage);
    pages->addWidget(reportPage);
    root->addWidget(pages, 1);

    connect(navigation, &QListWidget::currentRowChanged,
            pages, &QStackedWidget::setCurrentIndex);

    setCentralWidget(central);

    if (DatabaseManager::initializeDatabase()) {
        statusLabel = nullptr;
    } else {
        QMessageBox::critical(
            this,
            QStringLiteral("Database Error"),
            QStringLiteral("SmartCare could not initialize its database."));
    }
}
