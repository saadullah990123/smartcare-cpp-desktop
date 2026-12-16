#include "DepartmentManagement.h"
#include "../repositories/DepartmentRepository.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

DepartmentManagement::DepartmentManagement(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 24, 24, 24);

    auto *toolbar = new QHBoxLayout();
    searchEdit = new QLineEdit(this);
    searchEdit->setPlaceholderText(QStringLiteral("Search departments"));
    auto *searchButton = new QPushButton(QStringLiteral("Search"), this);
    auto *addButton = new QPushButton(QStringLiteral("Add Department"), this);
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
    table->setColumnCount(4);
    table->setHorizontalHeaderLabels(
        {QStringLiteral("ID"), QStringLiteral("Name"),
         QStringLiteral("Description"), QStringLiteral("Status")});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(table);

    connect(searchButton, &QPushButton::clicked, this, &DepartmentManagement::search);
    connect(searchEdit, &QLineEdit::returnPressed, this, &DepartmentManagement::search);
    connect(addButton, &QPushButton::clicked, this, &DepartmentManagement::addDepartment);
    connect(editButton, &QPushButton::clicked, this, &DepartmentManagement::editDepartment);
    connect(deactivateButton, &QPushButton::clicked,
            this, &DepartmentManagement::deactivateDepartment);
    connect(refreshButton, &QPushButton::clicked, this, &DepartmentManagement::refresh);

    refresh();
}

void DepartmentManagement::refresh()
{
    DepartmentRepository repository;
    const auto departments = repository.list(false);
    table->setRowCount(static_cast<int>(departments.size()));
    for (int row = 0; row < static_cast<int>(departments.size()); ++row) {
        const Department &department = departments[row];
        table->setItem(row, 0, new QTableWidgetItem(QString::number(department.id())));
        table->setItem(row, 1, new QTableWidgetItem(department.name()));
        table->setItem(row, 2, new QTableWidgetItem(department.description()));
        table->setItem(row, 3,
                       new QTableWidgetItem(department.isActive()
                                                ? QStringLiteral("Active")
                                                : QStringLiteral("Inactive")));
    }
}

void DepartmentManagement::search()
{
    const QString text = searchEdit->text().trimmed().toLower();
    DepartmentRepository repository;
    const auto departments = repository.list(false);
    table->setRowCount(0);
    for (const Department &department : departments) {
        if (!text.isEmpty()
            && !department.name().toLower().contains(text)
            && !department.description().toLower().contains(text)) {
            continue;
        }
        const int row = table->rowCount();
        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(QString::number(department.id())));
        table->setItem(row, 1, new QTableWidgetItem(department.name()));
        table->setItem(row, 2, new QTableWidgetItem(department.description()));
        table->setItem(row, 3,
                       new QTableWidgetItem(department.isActive()
                                                ? QStringLiteral("Active")
                                                : QStringLiteral("Inactive")));
    }
}

void DepartmentManagement::addDepartment()
{
    bool accepted = false;
    const QString name = QInputDialog::getText(
        this, QStringLiteral("Add Department"),
        QStringLiteral("Department name:"), QLineEdit::Normal,
        QString(), &accepted);
    if (!accepted || name.trimmed().isEmpty()) {
        return;
    }
    const QString description = QInputDialog::getMultiLineText(
        this, QStringLiteral("Add Department"),
        QStringLiteral("Description:"), QString(), &accepted);
    if (!accepted) {
        return;
    }

    Department department;
    department.setName(name);
    department.setDescription(description);
    DepartmentRepository repository;
    if (!repository.insert(department)) {
        QMessageBox::warning(this, QStringLiteral("Add Failed"),
                             QStringLiteral("The department could not be saved."));
        return;
    }
    QMessageBox::information(this, QStringLiteral("Success"),
                             QStringLiteral("Department added."));
    refresh();
}

void DepartmentManagement::editDepartment()
{
    const int row = table->currentRow();
    if (row < 0) {
        QMessageBox::information(this, QStringLiteral("No Selection"),
                                 QStringLiteral("Select a department to edit."));
        return;
    }
    DepartmentRepository repository;
    const int id = table->item(row, 0)->text().toInt();
    const auto existing = repository.findById(id);
    if (!existing) {
        return;
    }
    bool accepted = false;
    QString name = QInputDialog::getText(
        this, QStringLiteral("Edit Department"),
        QStringLiteral("Department name:"), QLineEdit::Normal,
        existing->name(), &accepted);
    if (!accepted || name.trimmed().isEmpty()) {
        return;
    }
    const QString description = QInputDialog::getMultiLineText(
        this, QStringLiteral("Edit Department"),
        QStringLiteral("Description:"), existing->description(), &accepted);
    if (!accepted) {
        return;
    }
    Department department = *existing;
    department.setName(name);
    department.setDescription(description);
    if (!repository.update(department)) {
        QMessageBox::warning(this, QStringLiteral("Update Failed"),
                             QStringLiteral("The department could not be updated."));
        return;
    }
    QMessageBox::information(this, QStringLiteral("Success"),
                             QStringLiteral("Department updated."));
    refresh();
}

void DepartmentManagement::deactivateDepartment()
{
    const int row = table->currentRow();
    if (row < 0) {
        QMessageBox::information(this, QStringLiteral("No Selection"),
                                 QStringLiteral("Select a department to deactivate."));
        return;
    }
    if (QMessageBox::question(
            this, QStringLiteral("Confirm Deactivation"),
            QStringLiteral("Deactivate this department?"),
            QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes) {
        return;
    }
    DepartmentRepository repository;
    const int id = table->item(row, 0)->text().toInt();
    if (!repository.deactivate(id)) {
        QMessageBox::warning(this, QStringLiteral("Deactivation Failed"),
                             QStringLiteral("The department could not be deactivated."));
        return;
    }
    refresh();
}
