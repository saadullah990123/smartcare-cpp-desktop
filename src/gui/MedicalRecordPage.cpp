#include "MedicalRecordPage.h"
#include "../repositories/MedicalRecordRepository.h"
#include "../repositories/DoctorRepository.h"
#include "../repositories/PatientRepository.h"

#include <QComboBox>
#include <QDateEdit>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTextEdit>
#include <QVBoxLayout>

MedicalRecordPage::MedicalRecordPage(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 24, 24, 24);

    auto *toolbar = new QHBoxLayout();
    auto *addButton = new QPushButton(QStringLiteral("Add Record"), this);
    auto *editButton = new QPushButton(QStringLiteral("Edit Notes"), this);
    auto *refreshButton = new QPushButton(QStringLiteral("Refresh"), this);
    toolbar->addStretch();
    toolbar->addWidget(addButton);
    toolbar->addWidget(editButton);
    toolbar->addWidget(refreshButton);
    layout->addLayout(toolbar);

    table = new QTableWidget(this);
    table->setColumnCount(6);
    table->setHorizontalHeaderLabels(
        {QStringLiteral("ID"), QStringLiteral("Patient"), QStringLiteral("Doctor"),
         QStringLiteral("Visit Date"), QStringLiteral("Appointment"),
         QStringLiteral("Notes")});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(table);

    connect(addButton, &QPushButton::clicked, this, &MedicalRecordPage::addRecord);
    connect(editButton, &QPushButton::clicked, this, &MedicalRecordPage::editRecord);
    connect(refreshButton, &QPushButton::clicked, this, &MedicalRecordPage::refresh);
    refresh();
}

void MedicalRecordPage::refresh()
{
    MedicalRecordRepository recordRepository;
    PatientRepository patientRepository;
    DoctorRepository doctorRepository;
    table->setRowCount(0);

    // In the current admin view, list records by patient for each active patient.
    const auto patients = patientRepository.list(false);
    for (const Patient &patient : patients) {
        for (const MedicalRecord &record :
             recordRepository.listForPatient(patient.id())) {
            QString patientName = patient.name();
            QString doctorName;
            if (const auto doctor = doctorRepository.findById(record.doctorId())) {
                doctorName = doctor->name();
            }
            const int row = table->rowCount();
            table->insertRow(row);
            table->setItem(row, 0, new QTableWidgetItem(QString::number(record.id())));
            table->setItem(row, 1, new QTableWidgetItem(patientName));
            table->setItem(row, 2, new QTableWidgetItem(doctorName));
            table->setItem(row, 3,
                           new QTableWidgetItem(record.visitDate().toString(Qt::ISODate)));
            table->setItem(row, 4,
                           new QTableWidgetItem(QString::number(record.appointmentId())));
            table->setItem(row, 5, new QTableWidgetItem(record.notes()));
        }
    }
}

void MedicalRecordPage::addRecord()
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
    dialog.setWindowTitle(QStringLiteral("Add Medical Record"));
    auto *layout = new QFormLayout(&dialog);
    QComboBox patientCombo, doctorCombo;
    for (const Patient &patient : patients) {
        patientCombo.addItem(patient.name(), patient.id());
    }
    for (const Doctor &doctor : doctors) {
        doctorCombo.addItem(doctor.name(), doctor.id());
    }
    QDateEdit dateEdit;
    dateEdit.setCalendarPopup(true);
    dateEdit.setMaximumDate(QDate::currentDate());
    dateEdit.setDate(QDate::currentDate());
    QTextEdit notesEdit;
    layout->addRow(QStringLiteral("Patient:"), &patientCombo);
    layout->addRow(QStringLiteral("Doctor:"), &doctorCombo);
    layout->addRow(QStringLiteral("Visit date:"), &dateEdit);
    layout->addRow(QStringLiteral("Notes:"), &notesEdit);
    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    layout->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }
    MedicalRecord record;
    record.setPatientId(patientCombo.currentData().toInt());
    record.setDoctorId(doctorCombo.currentData().toInt());
    record.setVisitDate(dateEdit.date());
    record.setNotes(notesEdit.toPlainText());
    if (!record.validate()) {
        QMessageBox::warning(this, QStringLiteral("Invalid Record"),
                             QStringLiteral("Visit date and notes are required."));
        return;
    }
    MedicalRecordRepository repository;
    if (!repository.insert(record)) {
        QMessageBox::warning(this, QStringLiteral("Save Failed"),
                             QStringLiteral("The medical record could not be saved."));
        return;
    }
    refresh();
}

void MedicalRecordPage::editRecord()
{
    const int row = table->currentRow();
    if (row < 0) {
        QMessageBox::information(this, QStringLiteral("No Selection"),
                                 QStringLiteral("Select a record."));
        return;
    }
    const int recordId = table->item(row, 0)->text().toInt();
    MedicalRecordRepository repository;
    const auto record = repository.findById(recordId);
    if (!record) {
        return;
    }
    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Edit Medical Record"));
    auto *layout = new QFormLayout(&dialog);
    QTextEdit notesEdit(record->notes());
    layout->addRow(QStringLiteral("Notes:"), &notesEdit);
    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    layout->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }
    MedicalRecord updated = *record;
    updated.setNotes(notesEdit.toPlainText());
    if (!repository.update(updated)) {
        QMessageBox::warning(this, QStringLiteral("Update Failed"),
                             QStringLiteral("The record could not be updated."));
        return;
    }
    refresh();
}
