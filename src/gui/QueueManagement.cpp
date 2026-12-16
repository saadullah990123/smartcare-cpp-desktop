#include "QueueManagement.h"
#include "../repositories/PatientRepository.h"

#include <QComboBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

QueueManagement::QueueManagement(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 24, 24, 24);

    auto *toolbar = new QHBoxLayout();
    patientCombo = new QComboBox(this);
    PatientRepository repository;
    for (const Patient &patient : repository.list(true)) {
        patientCombo->addItem(patient.name(), patient.id());
    }
    auto *enqueueButton = new QPushButton(QStringLiteral("Enqueue"), this);
    auto *dequeueButton = new QPushButton(QStringLiteral("Call Next"), this);
    toolbar->addWidget(patientCombo, 1);
    toolbar->addWidget(enqueueButton);
    toolbar->addWidget(dequeueButton);
    layout->addLayout(toolbar);

    table = new QTableWidget(this);
    table->setColumnCount(3);
    table->setHorizontalHeaderLabels(
        {QStringLiteral("Queue Position"), QStringLiteral("Patient ID"),
         QStringLiteral("Patient")});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(table);

    connect(enqueueButton, &QPushButton::clicked, this, &QueueManagement::enqueue);
    connect(dequeueButton, &QPushButton::clicked, this, &QueueManagement::dequeue);
    refresh();
}

void QueueManagement::enqueue()
{
    if (patientCombo->count() == 0) {
        QMessageBox::information(this, QStringLiteral("Patients Required"),
                                 QStringLiteral("Add an active patient first."));
        return;
    }
    queue_.enqueuePatient(patientCombo->currentData().toInt());
    refresh();
}

void QueueManagement::dequeue()
{
    if (queue_.getQueueSize() == 0) {
        QMessageBox::information(this, QStringLiteral("Queue Empty"),
                                 QStringLiteral("There are no waiting patients."));
        return;
    }
    const int patientId = queue_.getNextPatient().value_or(0);
    queue_.dequeuePatient();
    PatientRepository repository;
    const auto patient = repository.findById(patientId);
    if (patient) {
        QMessageBox::information(this, QStringLiteral("Next Patient"),
                                 QStringLiteral("Call next: %1").arg(patient->name()));
    }
    refresh();
}

void QueueManagement::refresh()
{
    const auto queued = queue_.snapshot();
    table->setRowCount(static_cast<int>(queued.size()));
    PatientRepository repository;
    for (int position = 0; position < static_cast<int>(queued.size()); ++position) {
        table->setItem(position, 0,
                       new QTableWidgetItem(QString::number(position + 1)));
        table->setItem(position, 1,
                       new QTableWidgetItem(QString::number(queued[position])));
        QString name = QStringLiteral("Unknown");
        if (const auto patient = repository.findById(queued[position])) {
            name = patient->name();
        }
        table->setItem(position, 2, new QTableWidgetItem(name));
    }
}
