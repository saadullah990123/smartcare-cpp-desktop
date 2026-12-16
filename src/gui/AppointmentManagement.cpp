#include "AppointmentManagement.h"
#include "../repositories/AppointmentRepository.h"
#include "../repositories/DoctorRepository.h"
#include "../repositories/PatientRepository.h"

#include <QComboBox>
#include <QDateEdit>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTimeEdit>
#include <QVBoxLayout>

AppointmentManagement::AppointmentManagement(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 24, 24, 24);

    auto *toolbar = new QHBoxLayout();
    auto *addButton = new QPushButton(QStringLiteral("Book Appointment"), this);
    auto *statusButton = new QPushButton(QStringLiteral("Update Status"), this);
    auto *rescheduleButton = new QPushButton(QStringLiteral("Reschedule"), this);
    auto *cancelButton = new QPushButton(QStringLiteral("Cancel"), this);
    auto *refreshButton = new QPushButton(QStringLiteral("Refresh"), this);
    toolbar->addStretch();
    toolbar->addWidget(addButton);
    toolbar->addWidget(statusButton);
    toolbar->addWidget(rescheduleButton);
    toolbar->addWidget(cancelButton);
    toolbar->addWidget(refreshButton);
    layout->addLayout(toolbar);

    table = new QTableWidget(this);
    table->setColumnCount(8);
    table->setHorizontalHeaderLabels({
        QStringLiteral("ID"), QStringLiteral("Patient"), QStringLiteral("Doctor"),
        QStringLiteral("Department"), QStringLiteral("Date"), QStringLiteral("Time"),
        QStringLiteral("Status"), QStringLiteral("Token")});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(table);

    connect(addButton, &QPushButton::clicked,
            this, &AppointmentManagement::addAppointment);
    connect(statusButton, &QPushButton::clicked,
            this, &AppointmentManagement::updateStatus);
    connect(rescheduleButton, &QPushButton::clicked,
            this, &AppointmentManagement::reschedule);
    connect(cancelButton, &QPushButton::clicked,
            this, &AppointmentManagement::cancelAppointment);
    connect(refreshButton, &QPushButton::clicked,
            this, &AppointmentManagement::refresh);
    refresh();
}

void AppointmentManagement::refresh()
{
    AppointmentRepository appointmentRepository;
    DoctorRepository doctorRepository;
    PatientRepository patientRepository;
    const auto appointments = appointmentRepository.list();
    table->setRowCount(static_cast<int>(appointments.size()));

    for (int row = 0; row < static_cast<int>(appointments.size()); ++row) {
        const Appointment &appointment = appointments[row];
        QString patientName;
        QString doctorName;
        if (const auto patient = patientRepository.findById(appointment.patientId())) {
            patientName = patient->name();
        }
        if (const auto doctor = doctorRepository.findById(appointment.doctorId())) {
            doctorName = doctor->name();
        }
        table->setItem(row, 0,
                       new QTableWidgetItem(QString::number(appointment.id())));
        table->setItem(row, 1, new QTableWidgetItem(patientName));
        table->setItem(row, 2, new QTableWidgetItem(doctorName));
        table->setItem(row, 3,
                       new QTableWidgetItem(QString::number(appointment.departmentId())));
        table->setItem(row, 4,
                       new QTableWidgetItem(appointment.date().toString(Qt::ISODate)));
        table->setItem(row, 5,
                       new QTableWidgetItem(appointment.time().toString("HH:mm")));
        table->setItem(row, 6,
                       new QTableWidgetItem(Appointment::statusToString(appointment.status())));
        table->setItem(row, 7,
                       new QTableWidgetItem(QString::number(appointment.tokenNumber())));
    }
}

void AppointmentManagement::addAppointment()
{
    PatientRepository patientRepository;
    DoctorRepository doctorRepository;
    const auto patients = patientRepository.list(true);
    const auto doctors = doctorRepository.list(true);
    if (patients.empty() || doctors.empty()) {
        QMessageBox::information(this, QStringLiteral("Data Required"),
                                 QStringLiteral("Add active patients and doctors first."));
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Book Appointment"));
    auto *layout = new QFormLayout(&dialog);
    QComboBox patientCombo;
    QComboBox doctorCombo;
    for (const Patient &patient : patients) {
        patientCombo.addItem(patient.name(), patient.id());
    }
    for (const Doctor &doctor : doctors) {
        doctorCombo.addItem(doctor.name(), doctor.id());
    }
    QDateEdit dateEdit;
    dateEdit.setCalendarPopup(true);
    dateEdit.setMinimumDate(QDate::currentDate());
    dateEdit.setDate(QDate::currentDate());
    QTimeEdit timeEdit;
    timeEdit.setTime(QTime(9, 0));
    layout->addRow(QStringLiteral("Patient:"), &patientCombo);
    layout->addRow(QStringLiteral("Doctor:"), &doctorCombo);
    layout->addRow(QStringLiteral("Date:"), &dateEdit);
    layout->addRow(QStringLiteral("Time:"), &timeEdit);

    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    layout->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    const int doctorId = doctorCombo.currentData().toInt();
    const auto doctor = doctorRepository.findById(doctorId);
    if (!doctor) {
        return;
    }

    Appointment appointment;
    appointment.setPatientId(patientCombo.currentData().toInt());
    appointment.setDoctorId(doctorId);
    appointment.setDepartmentId(doctor->departmentId());
    appointment.setDate(dateEdit.date());
    appointment.setTime(timeEdit.time());
    appointment.setStatus(AppointmentStatus::Pending);
    appointment.setTokenNumber(
        static_cast<int>(AppointmentRepository().listForDoctor(doctorId).size()) + 1);

    AppointmentRepository repository;
    if (!repository.insert(appointment)) {
        QMessageBox::warning(this, QStringLiteral("Appointment Unavailable"),
                             QStringLiteral("This slot is invalid or already booked."));
        return;
    }
    QMessageBox::information(this, QStringLiteral("Success"),
                             QStringLiteral("Appointment booked."));
    refresh();
}

void AppointmentManagement::updateStatus()
{
    const int row = table->currentRow();
    if (row < 0) {
        QMessageBox::information(this, QStringLiteral("No Selection"),
                                 QStringLiteral("Select an appointment."));
        return;
    }
    const QStringList options = {
        QStringLiteral("Pending"), QStringLiteral("Confirmed"),
        QStringLiteral("Completed"), QStringLiteral("NoShow"),
        QStringLiteral("Cancelled")};
    bool accepted = false;
    const QString selection = QInputDialog::getItem(
        this, QStringLiteral("Update Status"),
        QStringLiteral("Status:"), options, 0, false, &accepted);
    if (!accepted) {
        return;
    }
    AppointmentStatus status;
    if (!Appointment::stringToStatus(selection, status)) {
        return;
    }
    AppointmentRepository repository;
    if (!repository.updateStatus(table->item(row, 0)->text().toInt(), status)) {
        QMessageBox::warning(this, QStringLiteral("Update Failed"),
                             QStringLiteral("The status could not be updated."));
        return;
    }
    refresh();
}

void AppointmentManagement::reschedule()
{
    const int row = table->currentRow();
    if (row < 0) {
        QMessageBox::information(this, QStringLiteral("No Selection"),
                                 QStringLiteral("Select an appointment."));
        return;
    }
    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Reschedule"));
    auto *layout = new QFormLayout(&dialog);
    QDateEdit dateEdit;
    dateEdit.setCalendarPopup(true);
    dateEdit.setMinimumDate(QDate::currentDate());
    dateEdit.setDate(QDate::fromString(table->item(row, 4)->text(), Qt::ISODate));
    QTimeEdit timeEdit;
    timeEdit.setTime(QTime::fromString(table->item(row, 5)->text(), "HH:mm"));
    layout->addRow(QStringLiteral("New date:"), &dateEdit);
    layout->addRow(QStringLiteral("New time:"), &timeEdit);
    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    layout->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }
    AppointmentRepository repository;
    if (!repository.reschedule(table->item(row, 0)->text().toInt(),
                               dateEdit.date(), timeEdit.time())) {
        QMessageBox::warning(this, QStringLiteral("Reschedule Failed"),
                             QStringLiteral("The slot is unavailable or the appointment cannot be changed."));
        return;
    }
    refresh();
}

void AppointmentManagement::cancelAppointment()
{
    const int row = table->currentRow();
    if (row < 0) {
        QMessageBox::information(this, QStringLiteral("No Selection"),
                                 QStringLiteral("Select an appointment."));
        return;
    }
    if (QMessageBox::question(
            this, QStringLiteral("Confirm Cancellation"),
            QStringLiteral("Cancel this appointment?"),
            QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes) {
        return;
    }
    AppointmentRepository repository;
    if (!repository.updateStatus(
            table->item(row, 0)->text().toInt(),
            AppointmentStatus::Cancelled)) {
        QMessageBox::warning(this, QStringLiteral("Cancellation Failed"),
                             QStringLiteral("The appointment could not be cancelled."));
        return;
    }
    refresh();
}
