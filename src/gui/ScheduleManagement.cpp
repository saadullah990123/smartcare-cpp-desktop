#include "ScheduleManagement.h"
#include "../repositories/DoctorRepository.h"
#include "../repositories/ScheduleRepository.h"

#include <QComboBox>
#include <QDateEdit>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QTimeEdit>
#include <QVBoxLayout>

ScheduleManagement::ScheduleManagement(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 24, 24, 24);

    auto *toolbar = new QHBoxLayout();
    doctorCombo = new QComboBox(this);
    DoctorRepository doctors;
    for (const Doctor &doctor : doctors.list(true)) {
        doctorCombo->addItem(doctor.name(), doctor.id());
    }
    auto *refreshButton = new QPushButton(QStringLiteral("Refresh"), this);
    auto *addButton = new QPushButton(QStringLiteral("Add Schedule"), this);
    auto *deactivateButton = new QPushButton(QStringLiteral("Deactivate"), this);
    toolbar->addWidget(doctorCombo, 1);
    toolbar->addWidget(refreshButton);
    toolbar->addWidget(addButton);
    toolbar->addWidget(deactivateButton);
    layout->addLayout(toolbar);

    table = new QTableWidget(this);
    table->setColumnCount(6);
    table->setHorizontalHeaderLabels(
        {QStringLiteral("ID"), QStringLiteral("Date"), QStringLiteral("Start"),
         QStringLiteral("End"), QStringLiteral("Duration"), QStringLiteral("Status")});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(table);

    connect(doctorCombo, &QComboBox::currentIndexChanged, this, &ScheduleManagement::refresh);
    connect(refreshButton, &QPushButton::clicked, this, &ScheduleManagement::refresh);
    connect(addButton, &QPushButton::clicked, this, &ScheduleManagement::addSchedule);
    connect(deactivateButton, &QPushButton::clicked,
            this, &ScheduleManagement::deactivateSchedule);
    refresh();
}

void ScheduleManagement::refresh()
{
    table->setRowCount(0);
    if (doctorCombo->count() == 0) {
        return;
    }
    ScheduleRepository repository;
    const auto schedules =
        repository.listForDoctor(doctorCombo->currentData().toInt());
    table->setRowCount(static_cast<int>(schedules.size()));
    for (int row = 0; row < static_cast<int>(schedules.size()); ++row) {
        const Schedule &schedule = schedules[row];
        table->setItem(row, 0, new QTableWidgetItem(QString::number(schedule.id())));
        table->setItem(row, 1, new QTableWidgetItem(schedule.date().toString(Qt::ISODate)));
        table->setItem(row, 2, new QTableWidgetItem(schedule.startTime().toString("HH:mm")));
        table->setItem(row, 3, new QTableWidgetItem(schedule.endTime().toString("HH:mm")));
        table->setItem(row, 4,
                       new QTableWidgetItem(QString::number(schedule.slotDurationMinutes())));
        table->setItem(row, 5,
                       new QTableWidgetItem(schedule.isActive()
                                                ? QStringLiteral("Active")
                                                : QStringLiteral("Inactive")));
    }
}

void ScheduleManagement::addSchedule()
{
    if (doctorCombo->count() == 0) {
        QMessageBox::information(this, QStringLiteral("Doctors Required"),
                                 QStringLiteral("Add an active doctor first."));
        return;
    }
    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Add Schedule"));
    auto *layout = new QFormLayout(&dialog);
    QDateEdit dateEdit;
    dateEdit.setCalendarPopup(true);
    dateEdit.setMinimumDate(QDate::currentDate());
    dateEdit.setDate(QDate::currentDate());
    QTimeEdit startEdit, endEdit;
    startEdit.setTime(QTime(9, 0));
    endEdit.setTime(QTime(17, 0));
    QSpinBox durationEdit;
    durationEdit.setRange(10, 240);
    durationEdit.setValue(30);
    layout->addRow(QStringLiteral("Date:"), &dateEdit);
    layout->addRow(QStringLiteral("Start:"), &startEdit);
    layout->addRow(QStringLiteral("End:"), &endEdit);
    layout->addRow(QStringLiteral("Slot duration:"), &durationEdit);
    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    layout->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }
    Schedule schedule;
    schedule.setDoctorId(doctorCombo->currentData().toInt());
    schedule.setDate(dateEdit.date());
    schedule.setStartTime(startEdit.time());
    schedule.setEndTime(endEdit.time());
    schedule.setSlotDurationMinutes(durationEdit.value());
    schedule.setActive(true);
    ScheduleRepository repository;
    if (!repository.insert(schedule)) {
        QMessageBox::warning(this, QStringLiteral("Invalid Schedule"),
                             QStringLiteral("Start time must precede end time."));
        return;
    }
    refresh();
}

void ScheduleManagement::deactivateSchedule()
{
    const int row = table->currentRow();
    if (row < 0) {
        return;
    }
    if (QMessageBox::question(
            this, QStringLiteral("Confirm"),
            QStringLiteral("Deactivate this schedule?"),
            QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes) {
        return;
    }
    ScheduleRepository repository;
    if (!repository.deactivate(table->item(row, 0)->text().toInt())) {
        QMessageBox::warning(this, QStringLiteral("Failed"),
                             QStringLiteral("The schedule could not be deactivated."));
        return;
    }
    refresh();
}
