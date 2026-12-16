#include "DoctorManagement.h"
#include "../repositories/DepartmentRepository.h"
#include "../repositories/DoctorRepository.h"
#include "../utils/PasswordHasher.h"

#include <QComboBox>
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

DoctorManagement::DoctorManagement(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 24, 24, 24);

    auto *toolbar = new QHBoxLayout();
    searchEdit = new QLineEdit(this);
    searchEdit->setPlaceholderText(QStringLiteral("Search doctors"));
    auto *searchButton = new QPushButton(QStringLiteral("Search"), this);
    auto *addButton = new QPushButton(QStringLiteral("Add Doctor"), this);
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
         QStringLiteral("Phone"), QStringLiteral("Specialization"),
         QStringLiteral("Department"), QStringLiteral("Fee")});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(table);

    connect(searchButton, &QPushButton::clicked, this, &DoctorManagement::search);
    connect(searchEdit, &QLineEdit::returnPressed, this, &DoctorManagement::search);
    connect(addButton, &QPushButton::clicked, this, &DoctorManagement::addDoctor);
    connect(editButton, &QPushButton::clicked, this, &DoctorManagement::editDoctor);
    connect(deactivateButton, &QPushButton::clicked,
            this, &DoctorManagement::deactivateDoctor);
    connect(refreshButton, &QPushButton::clicked, this, &DoctorManagement::refresh);

    refresh();
}

void DoctorManagement::refresh()
{
    DoctorRepository repository;
    const auto doctors = repository.list(false);
    DepartmentRepository departments;
    table->setRowCount(static_cast<int>(doctors.size()));
    for (int row = 0; row < static_cast<int>(doctors.size()); ++row) {
        const Doctor &doctor = doctors[row];
        QString departmentName;
        if (const auto department = departments.findById(doctor.departmentId())) {
            departmentName = department->name();
        }
        table->setItem(row, 0, new QTableWidgetItem(QString::number(doctor.id())));
        table->setItem(row, 1, new QTableWidgetItem(doctor.name()));
        table->setItem(row, 2, new QTableWidgetItem(doctor.email()));
        table->setItem(row, 3, new QTableWidgetItem(doctor.phone()));
        table->setItem(row, 4, new QTableWidgetItem(doctor.specialization()));
        table->setItem(row, 5, new QTableWidgetItem(departmentName));
        table->setItem(row, 6,
                       new QTableWidgetItem(QString::number(doctor.consultationFee(), 'f', 2)));
    }
}

void DoctorManagement::search()
{
    DoctorRepository repository;
    const auto doctors = repository.search(searchEdit->text());
    DepartmentRepository departments;
    table->setRowCount(static_cast<int>(doctors.size()));
    for (int row = 0; row < static_cast<int>(doctors.size()); ++row) {
        const Doctor &doctor = doctors[row];
        QString departmentName;
        if (const auto department = departments.findById(doctor.departmentId())) {
            departmentName = department->name();
        }
        table->setItem(row, 0, new QTableWidgetItem(QString::number(doctor.id())));
        table->setItem(row, 1, new QTableWidgetItem(doctor.name()));
        table->setItem(row, 2, new QTableWidgetItem(doctor.email()));
        table->setItem(row, 3, new QTableWidgetItem(doctor.phone()));
        table->setItem(row, 4, new QTableWidgetItem(doctor.specialization()));
        table->setItem(row, 5, new QTableWidgetItem(departmentName));
        table->setItem(row, 6,
                       new QTableWidgetItem(QString::number(doctor.consultationFee(), 'f', 2)));
    }
}

void DoctorManagement::addDoctor()
{
    DepartmentRepository departments;
    const auto departmentList = departments.list(true);
    if (departmentList.empty()) {
        QMessageBox::information(this, QStringLiteral("Departments Required"),
                                 QStringLiteral("Add an active department first."));
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Add Doctor"));
    auto *layout = new QFormLayout(&dialog);
    QLineEdit nameEdit, emailEdit, phoneEdit, specializationEdit, passwordEdit, feeEdit;
    passwordEdit.setEchoMode(QLineEdit::Password);
    feeEdit.setText(QStringLiteral("0.00"));
    QComboBox departmentCombo;
    for (const Department &department : departmentList) {
        departmentCombo.addItem(department.name(), department.id());
    }
    layout->addRow(QStringLiteral("Full name:"), &nameEdit);
    layout->addRow(QStringLiteral("Email:"), &emailEdit);
    layout->addRow(QStringLiteral("Phone:"), &phoneEdit);
    layout->addRow(QStringLiteral("Password:"), &passwordEdit);
    layout->addRow(QStringLiteral("Specialization:"), &specializationEdit);
    layout->addRow(QStringLiteral("Department:"), &departmentCombo);
    layout->addRow(QStringLiteral("Consultation fee:"), &feeEdit);
    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    layout->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    bool feeOk = false;
    const double fee = feeEdit.text().toDouble(&feeOk);
    if (nameEdit.text().trimmed().isEmpty()
        || !emailEdit.text().contains('@')
        || phoneEdit.text().trimmed().isEmpty()
        || specializationEdit.text().trimmed().isEmpty()
        || passwordEdit.text().size() < 10
        || !feeOk || fee < 0.0) {
        QMessageBox::warning(this, QStringLiteral("Invalid Input"),
                             QStringLiteral("Complete all fields and use a valid fee/password."));
        return;
    }

    Doctor doctor;
    doctor.setName(nameEdit.text());
    doctor.setEmail(emailEdit.text());
    doctor.setPhone(phoneEdit.text());
    doctor.setPasswordHash(PasswordHasher::hashPassword(passwordEdit.text()));
    doctor.setSpecialization(specializationEdit.text());
    doctor.setDepartmentId(departmentCombo.currentData().toInt());
    doctor.setConsultationFee(fee);
    doctor.setActive(true);
    if (doctor.passwordHash().isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("Security Error"),
                             QStringLiteral("The password could not be secured."));
        return;
    }
    DoctorRepository repository;
    if (!repository.insert(doctor)) {
        QMessageBox::warning(this, QStringLiteral("Add Failed"),
                             QStringLiteral("The doctor could not be saved."));
        return;
    }
    QMessageBox::information(this, QStringLiteral("Success"),
                             QStringLiteral("Doctor added."));
    refresh();
}

void DoctorManagement::editDoctor()
{
    const int row = table->currentRow();
    if (row < 0) {
        QMessageBox::information(this, QStringLiteral("No Selection"),
                                 QStringLiteral("Select a doctor to edit."));
        return;
    }
    DoctorRepository repository;
    const auto doctor = repository.findById(table->item(row, 0)->text().toInt());
    if (!doctor) {
        return;
    }

    DepartmentRepository departments;
    const auto departmentList = departments.list(false);
    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Edit Doctor"));
    auto *layout = new QFormLayout(&dialog);
    QLineEdit nameEdit(doctor->name()), emailEdit(doctor->email()),
              phoneEdit(doctor->phone()), specializationEdit(doctor->specialization()),
              feeEdit(QString::number(doctor->consultationFee(), 'f', 2));
    QComboBox departmentCombo;
    int departmentIndex = 0;
    for (int index = 0; index < static_cast<int>(departmentList.size()); ++index) {
        const Department &department = departmentList[index];
        departmentCombo.addItem(department.name(), department.id());
        if (department.id() == doctor->departmentId()) {
            departmentIndex = index;
        }
    }
    departmentCombo.setCurrentIndex(departmentIndex);
    layout->addRow(QStringLiteral("Full name:"), &nameEdit);
    layout->addRow(QStringLiteral("Email:"), &emailEdit);
    layout->addRow(QStringLiteral("Phone:"), &phoneEdit);
    layout->addRow(QStringLiteral("Specialization:"), &specializationEdit);
    layout->addRow(QStringLiteral("Department:"), &departmentCombo);
    layout->addRow(QStringLiteral("Consultation fee:"), &feeEdit);
    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    layout->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    bool feeOk = false;
    const double fee = feeEdit.text().toDouble(&feeOk);
    if (nameEdit.text().trimmed().isEmpty()
        || !emailEdit.text().contains('@')
        || specializationEdit.text().trimmed().isEmpty()
        || !feeOk || fee < 0.0) {
        QMessageBox::warning(this, QStringLiteral("Invalid Input"),
                             QStringLiteral("Complete all fields and use a valid fee."));
        return;
    }
    Doctor updated = *doctor;
    updated.setName(nameEdit.text());
    updated.setEmail(emailEdit.text());
    updated.setPhone(phoneEdit.text());
    updated.setSpecialization(specializationEdit.text());
    updated.setDepartmentId(departmentCombo.currentData().toInt());
    updated.setConsultationFee(fee);
    if (!repository.update(updated)) {
        QMessageBox::warning(this, QStringLiteral("Update Failed"),
                             QStringLiteral("The doctor could not be updated."));
        return;
    }
    QMessageBox::information(this, QStringLiteral("Success"),
                             QStringLiteral("Doctor updated."));
    refresh();
}

void DoctorManagement::deactivateDoctor()
{
    const int row = table->currentRow();
    if (row < 0) {
        QMessageBox::information(this, QStringLiteral("No Selection"),
                                 QStringLiteral("Select a doctor to deactivate."));
        return;
    }
    if (QMessageBox::question(
            this, QStringLiteral("Confirm Deactivation"),
            QStringLiteral("Deactivate this doctor? Historical records will be retained."),
            QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes) {
        return;
    }
    DoctorRepository repository;
    if (!repository.deactivate(table->item(row, 0)->text().toInt())) {
        QMessageBox::warning(this, QStringLiteral("Deactivation Failed"),
                             QStringLiteral("The doctor could not be deactivated."));
        return;
    }
    refresh();
}
