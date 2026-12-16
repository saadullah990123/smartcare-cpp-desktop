#include "ReportPage.h"
#include "../services/ReportService.h"

#include <QGridLayout>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

namespace
{
QLabel *createValueLabel(QWidget *parent)
{
    auto *label = new QLabel(QStringLiteral("0"), parent);
    QFont font = label->font();
    font.setPointSize(22);
    font.setBold(true);
    label->setFont(font);
    label->setAlignment(Qt::AlignCenter);
    return label;
}
}

ReportPage::ReportPage(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 24, 24, 24);

    auto *cards = new QGridLayout();
    auto addCard = [cards](const QString &title, QLabel **value, int column) {
        auto *card = new QWidget();
        auto *cardLayout = new QVBoxLayout(card);
        auto *titleLabel = new QLabel(title, card);
        titleLabel->setAlignment(Qt::AlignCenter);
        *value = createValueLabel(card);
        cardLayout->addWidget(titleLabel);
        cardLayout->addWidget(*value);
        cards->addWidget(card, 0, column);
    };
    addCard(QStringLiteral("Doctors"), &doctorsValue, 0);
    addCard(QStringLiteral("Patients"), &patientsValue, 1);
    addCard(QStringLiteral("Appointments"), &appointmentsValue, 2);
    addCard(QStringLiteral("Pending"), &pendingValue, 3);
    addCard(QStringLiteral("Revenue"), &revenueValue, 4);
    layout->addLayout(cards);

    auto *tables = new QHBoxLayout();
    statusTable = new QTableWidget(this);
    statusTable->setColumnCount(2);
    statusTable->setHorizontalHeaderLabels(
        {QStringLiteral("Status"), QStringLiteral("Count")});
    statusTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    revenueTable = new QTableWidget(this);
    revenueTable->setColumnCount(2);
    revenueTable->setHorizontalHeaderLabels(
        {QStringLiteral("Month"), QStringLiteral("Revenue")});
    revenueTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    tables->addWidget(statusTable);
    tables->addWidget(revenueTable);
    layout->addLayout(tables);

    auto *refreshButton = new QPushButton(QStringLiteral("Refresh"), this);
    layout->addWidget(refreshButton);
    connect(refreshButton, &QPushButton::clicked, this, &ReportPage::refresh);
    refresh();
}

void ReportPage::refresh()
{
    ReportService report;
    doctorsValue->setText(QString::number(report.totalDoctors()));
    patientsValue->setText(QString::number(report.totalPatients()));
    appointmentsValue->setText(QString::number(report.totalAppointments()));
    pendingValue->setText(QString::number(report.pendingAppointments()));
    revenueValue->setText(
        QStringLiteral("%1").arg(report.totalRevenue(), 0, 'f', 2));

    const auto statusCounts = report.appointmentStatusCounts();
    statusTable->setRowCount(statusCounts.size());
    int row = 0;
    for (auto it = statusCounts.cbegin(); it != statusCounts.cend(); ++it, ++row) {
        statusTable->setItem(row, 0, new QTableWidgetItem(it.key()));
        statusTable->setItem(row, 1,
                             new QTableWidgetItem(QString::number(it.value())));
    }

    const auto monthlyRevenue = report.revenueByMonth();
    revenueTable->setRowCount(monthlyRevenue.size());
    row = 0;
    for (auto it = monthlyRevenue.cbegin(); it != monthlyRevenue.cend(); ++it, ++row) {
        revenueTable->setItem(row, 0, new QTableWidgetItem(it.key()));
        revenueTable->setItem(row, 1,
                              new QTableWidgetItem(
                                  QString::number(it.value(), 'f', 2)));
    }
}
