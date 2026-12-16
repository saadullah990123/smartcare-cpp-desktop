#include "PatientManagement.h"
#include "../repositories/PatientRepository.h"
#include "../utils/PasswordHasher.h"

#include <QComboBox>
#include <QDateEdit>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

PatientManagement::PatientManagement(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 24, 24, 24);

    auto *toolbar = new QHBoxLayout();
    searchEdit = new QLineEdit(this);
    searchEdit->setPlaceholderText(QStringLiteral("Search patients"));
    auto *searchButton = new QPushButton(QStringLiteral("Search"), this);
    auto *addButton = new QPushButton(QStringLiteral("Add Patient"), this);
    auto *editButton = new QPushButton(QStringLiteral("Edit"), this);
    auto *deactivateButton = new QPushButton(QStringLiteral("Deactivate"), this);
    auto *refreshButton = new QPushButton(QStringLiteral("Refresh"), this);
    toolbar->addWidget(searchEdit, 1);
    toolbar->addWidget(searchButton);
    toolbar->addWidget(addButton);
    toolbar->addWidget(editButton);
    toolbar->addWidget(deactivateButton);
    toolbar->addWidget(refreshButton);
    layout->addLayout(toolbar);

    table = new QTableWidget(this);
    table->setColumnCount(7);
    table->setHorizontalHeaderLabels(
        {QStringLiteral("ID"), QStringLiteral("Name"), QStringLiteral("Email"),
         QStringLiteral("Phone"), QStringLiteral("Date of Birth"),
         QStringLiteral("Gender"), QStringLiteral("Status")});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(table);

    connect(searchButton, &QPushButton::clicked, this, &PatientManagement::search);
    connect(searchEdit, &QLineEdit::returnPressed, this, &PatientManagement::search);
    connect(addButton, &QPushButton::clicked, this, &PatientManagement::addPatient);
    connect(editButton, &QPushButton::clicked, this, &PatientManagement::editPatient);
    connect(deactivateButton, &QPushButton::clicked,
            this, &PatientManagement::deactivatePatient);
    connect(refreshButton, &QPushButton::clicked, this, &PatientManagement::refresh);

    refresh();
}

void PatientManagement::refresh()
{
    PatientRepository repository;
    const auto patients = repository.list(false);
    table->setRowCount(static_cast<int>(patients.size()));
    for (int row = 0; row < static_cast<int>(patients.size()); ++row) {
        const Patient &patient = patients[row];
        table->setItem(row, 0, new QTableWidgetItem(QString::number(patient.id())));
        table->setItem(row, 1, new QTableWidgetItem(patient.name()));
        table->setItem(row, 2, new QTableWidgetItem(patient.email()));
        table->setItem(row, 3, new QTableWidgetItem(patient.phone()));
        table->setItem(row, 4,
                       new QTableWidgetItem(patient.dateOfBirth().isValid()
                                                ? patient.dateOfBirth().toString(Qt::ISODate)
                                                : QString()));
        table->setItem(row, 5, new QTableWidgetItem(patient.gender()));
        table->setItem(row, 6,
                       new QTableWidgetItem(patient.isActive()
                                                ? QStringLiteral("Active")
                                                : QStringLiteral("Inactive")));
    }
}

void PatientManagement::search()
{
    PatientRepository repository;
    const auto patients = repository.search(searchEdit->text());
    table->setRowCount(static_cast<int>(patients.size()));
    for (int row = 0; row < static_cast<int>(patients.size()); ++row) {
        const Patient &patient = patients[row];
        table->setItem(row, 0, new QTableWidgetItem(QString::number(patient.id())));
        table->setItem(row, 1, new QTableWidgetItem(patient.name()));
        table->setItem(row, 2, new QTableWidgetItem(patient.email()));
        table->setItem(row, 3, new QTableWidgetItem(patient.phone()));
        table->setItem(row, 4,
                       new QTableWidgetItem(patient.dateOfBirth().isValid()
                                                ? patient.dateOfBirth().toString(Qt::ISODate)
                                                : QString()));
        table->setItem(row, 5, new QTableWidgetItem(patient.gender()));
        table->setItem(row, 6,
                       new QTableWidgetItem(patient.isActive()
                                                ? QStringLiteral("Active")
                                                : QStringLiteral("Inactive")));
    }
}

void PatientManagement::addPatient()
{
    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Add Patient"));
    auto *layout = new QFormLayout(&dialog);
    QLineEdit nameEdit, emailEdit, phoneEdit, addressEdit, passwordEdit;
    passwordEdit.setEchoMode(QLineEdit::Password);
    QDateEdit dateEdit;
    dateEdit.setCalendarPopup(true);
    dateEdit.setMaximumDate(QDate::currentDate());
    dateEdit.setDate(QDate::currentDate().addYears(-20));
    QComboBox genderCombo;
    genderCombo.addItems({QStringLiteral("Not specified"),
                          QStringLiteral("Female"),
                          QStringLiteral("Male"),
                          QStringLiteral("Other")});
    layout->addRow(QStringLiteral("Full name:"), &nameEdit);
    layout->addRow(QStringLiteral("Email:"), &emailEdit);
    layout->addRow(QStringLiteral("Phone:"), &phoneEdit);
    layout->addRow(QStringLiteral("Password:"), &passwordEdit);
    layout->addRow(QStringLiteral("Date of birth:"), &dateEdit);
    layout->addRow(QStringLiteral("Gender:"), &genderCombo);
    layout->addRow(QStringLiteral("Address:"), &addressEdit);
    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    layout->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }
    if (nameEdit.text().trimmed().isEmpty()
        || !emailEdit.text().contains('@')
        || phoneEdit.text().trimmed().isEmpty()
        || passwordEdit.text().size() < 10) {
        QMessageBox::warning(this, QStringLiteral("Invalid Input"),
                             QStringLiteral("Complete all fields and use a password of at least 10 characters."));
        return;
    }

    Patient patient;
    patient.setName(nameEdit.text());
    patient.setEmail(emailEdit.text());
    patient.setPhone(phoneEdit.text());
    patient.setAddress(addressEdit.text());
    patient.setDateOfBirth(dateEdit.date());
    patient.setGender(genderCombo.currentText());
    patient.setPasswordHash(PasswordHasher::hashPassword(passwordEdit.text()));
    patient.setActive(true);
    if (patient.passwordHash().isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("Security Error"),
                             QStringLiteral("The password could not be secured."));
        return;
    }
    PatientRepository repository;
    if (!repository.insert(patient)) {
        QMessageBox::warning(this, QStringLiteral("Add Failed"),
                             QStringLiteral("The patient could not be saved."));
        return;
    }
    QMessageBox::information(this, QStringLiteral("Success"),
                             QStringLiteral("Patient added."));
    refresh();
}

void PatientManagement::editPatient()
{
    const int row = table->currentRow();
    if (row < 0) {
        QMessageBox::information(this, QStringLiteral("No Selection"),
                                 QStringLiteral("Select a patient to edit."));
        return;
    }
    PatientRepository repository;
    const auto patient = repository.findById(table->item(row, 0)->text().toInt());
    if (!patient) {
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Edit Patient"));
    auto *layout = new QFormLayout(&dialog);
    QLineEdit nameEdit(patient->name()), emailEdit(patient->email()),
              phoneEdit(patient->phone()), addressEdit(patient->address());
    QDateEdit dateEdit;
    dateEdit.setCalendarPopup(true);
    dateEdit.setMaximumDate(QDate::currentDate());
    dateEdit.setDate(patient->dateOfBirth().isValid()
                         ? patient->dateOfBirth()
                         : QDate::currentDate().addYears(-20));
    QComboBox genderCombo;
    genderCombo.addItems({QStringLiteral("Not specified"),
                          QStringLiteral("Female"),
                          QStringLiteral("Male"),
                          QStringLiteral("Other")});
    const int genderIndex = genderCombo.findText(patient->gender());
    if (genderIndex >= 0) {
        genderCombo.setCurrentIndex(genderIndex);
    }
    layout->addRow(QStringLiteral("Full name:"), &nameEdit);
    layout->addRow(QStringLiteral("Email:"), &emailEdit);
    layout->addRow(QStringLiteral("Phone:"), &phoneEdit);
    layout->addRow(QStringLiteral("Date of birth:"), &dateEdit);
    layout->addRow(QStringLiteral("Gender:"), &genderCombo);
    layout->addRow(QStringLiteral("Address:"), &addressEdit);
    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    layout->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }
    if (nameEdit.text().trimmed().isEmpty()
        || !emailEdit.text().contains('@')
        || phoneEdit.text().trimmed().isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("Invalid Input"),
                             QStringLiteral("Complete the required fields."));
        return;
    }

    Patient updated = *patient;
    updated.setName(nameEdit.text());
    updated.setEmail(emailEdit.text());
    updated.setPhone(phoneEdit.text());
    updated.setAddress(addressEdit.text());
    updated.setDateOfBirth(dateEdit.date());
    updated.setGender(genderCombo.currentText());
    if (!repository.update(updated)) {
        QMessageBox::warning(this, QStringLiteral("Update Failed"),
                             QStringLiteral("The patient could not be updated."));
        return;
    }
    QMessageBox::information(this, QStringLiteral("Success"),
                             QStringLiteral("Patient updated."));
    refresh();
}

void PatientManagement::deactivatePatient()
{
    const int row = table->currentRow();
    if (row < 0) {
        QMessageBox::information(this, QStringLiteral("No Selection"),
                                 QStringLiteral("Select a patient to deactivate."));
        return;
    }
    if (QMessageBox::question(
            this, QStringLiteral("Confirm Deactivation"),
            QStringLiteral("Deactivate this patient? Historical records will be retained."),
            QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes) {
        return;
    }
    PatientRepository repository;
    if (!repository.deactivate(table->item(row, 0)->text().toInt())) {
        QMessageBox::warning(this, QStringLiteral("Deactivation Failed"),
                             QStringLiteral("The patient could not be deactivated."));
        return;
    }
    refresh();
}
