#include "BillingPage.h"
#include "../repositories/AppointmentRepository.h"
#include "../repositories/BillingRepository.h"
#include "../repositories/DoctorRepository.h"

#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QComboBox>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

BillingPage::BillingPage(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 24, 24, 24);

    auto *toolbar = new QHBoxLayout();
    auto *generateButton = new QPushButton(QStringLiteral("Generate Bill"), this);
    auto *paymentButton = new QPushButton(QStringLiteral("Record Payment"), this);
    auto *refreshButton = new QPushButton(QStringLiteral("Refresh"), this);
    toolbar->addStretch();
    toolbar->addWidget(generateButton);
    toolbar->addWidget(paymentButton);
    toolbar->addWidget(refreshButton);
    layout->addLayout(toolbar);

    table = new QTableWidget(this);
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels(
        {QStringLiteral("Bill ID"), QStringLiteral("Appointment"),
         QStringLiteral("Amount"), QStringLiteral("Status"),
         QStringLiteral("Created")});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(table);

    connect(generateButton, &QPushButton::clicked, this, &BillingPage::generateBill);
    connect(paymentButton, &QPushButton::clicked, this, &BillingPage::recordPayment);
    connect(refreshButton, &QPushButton::clicked, this, &BillingPage::refresh);
    refresh();
}

void BillingPage::refresh()
{
    BillingRepository repository;
    const auto bills = repository.list();
    table->setRowCount(static_cast<int>(bills.size()));
    for (int row = 0; row < static_cast<int>(bills.size()); ++row) {
        const Billing &bill = bills[row];
        table->setItem(row, 0, new QTableWidgetItem(QString::number(bill.id())));
        table->setItem(row, 1,
                       new QTableWidgetItem(QString::number(bill.appointmentId())));
        table->setItem(row, 2,
                       new QTableWidgetItem(QString::number(bill.totalAmount(), 'f', 2)));
        table->setItem(row, 3,
                       new QTableWidgetItem(Billing::statusToString(bill.paymentStatus())));
        table->setItem(row, 4, new QTableWidgetItem(QString()));
    }
}

void BillingPage::generateBill()
{
    AppointmentRepository appointments;
    DoctorRepository doctors;
    BillingRepository billing;
    const auto appointmentList = appointments.list();
    if (appointmentList.empty()) {
        QMessageBox::information(this, QStringLiteral("Appointments Required"),
                                 QStringLiteral("Create an appointment first."));
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Generate Bill"));
    auto *layout = new QFormLayout(&dialog);
    QComboBox appointmentCombo;
    for (const Appointment &appointment : appointmentList) {
        appointmentCombo.addItem(
            QStringLiteral("Appointment %1 - %2")
                .arg(appointment.id())
                .arg(Appointment::statusToString(appointment.status())),
            appointment.id());
    }
    QLineEdit amountEdit;
    amountEdit.setText(QStringLiteral("0.00"));
    layout->addRow(QStringLiteral("Appointment:"), &appointmentCombo);
    layout->addRow(QStringLiteral("Amount:"), &amountEdit);
    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    layout->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }
    bool ok = false;
    const double amount = amountEdit.text().toDouble(&ok);
    if (!ok || amount < 0.0) {
        QMessageBox::warning(this, QStringLiteral("Invalid Amount"),
                             QStringLiteral("Enter a valid amount."));
        return;
    }

    Billing bill;
    bill.setAppointmentId(appointmentCombo.currentData().toInt());
    bill.setTotalAmount(amount);
    bill.setPaymentStatus(PaymentStatus::Unpaid);
    if (!billing.generate(bill)) {
        QMessageBox::warning(this, QStringLiteral("Bill Failed"),
                             QStringLiteral("The bill could not be generated."));
        return;
    }
    refresh();
}

void BillingPage::recordPayment()
{
    const int row = table->currentRow();
    if (row < 0) {
        QMessageBox::information(this, QStringLiteral("No Selection"),
                                 QStringLiteral("Select a bill."));
        return;
    }
    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Record Payment"));
    auto *layout = new QFormLayout(&dialog);
    QLineEdit amountEdit, methodEdit, referenceEdit;
    methodEdit.setText(QStringLiteral("Cash"));
    layout->addRow(QStringLiteral("Amount:"), &amountEdit);
    layout->addRow(QStringLiteral("Method:"), &methodEdit);
    layout->addRow(QStringLiteral("Reference:"), &referenceEdit);
    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    layout->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }
    bool ok = false;
    const double amount = amountEdit.text().toDouble(&ok);
    if (!ok || amount <= 0.0 || methodEdit.text().trimmed().isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("Invalid Payment"),
                             QStringLiteral("Enter a valid amount and payment method."));
        return;
    }
    BillingRepository repository;
    if (!repository.recordPayment(
            table->item(row, 0)->text().toInt(),
            amount,
            methodEdit.text(),
            referenceEdit.text())) {
        QMessageBox::warning(this, QStringLiteral("Payment Failed"),
                             QStringLiteral("The payment could not be recorded."));
        return;
    }
    refresh();
}
