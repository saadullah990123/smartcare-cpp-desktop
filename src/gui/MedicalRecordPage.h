#pragma once

#include <QWidget>

class QTableWidget;

class MedicalRecordPage : public QWidget
{
    Q_OBJECT
public:
    explicit MedicalRecordPage(QWidget *parent = nullptr);

private slots:
    void refresh();
    void addRecord();
    void editRecord();

private:
    QTableWidget *table = nullptr;
};
