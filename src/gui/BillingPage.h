#pragma once

#include <QWidget>

class QTableWidget;

class BillingPage : public QWidget
{
    Q_OBJECT
public:
    explicit BillingPage(QWidget *parent = nullptr);

private slots:
    void refresh();
    void generateBill();
    void recordPayment();

private:
    QTableWidget *table = nullptr;
};
