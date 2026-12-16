#pragma once

#include <QWidget>

class QLineEdit;
class QTableWidget;

class PatientManagement : public QWidget
{
    Q_OBJECT
public:
    explicit PatientManagement(QWidget *parent = nullptr);

private slots:
    void refresh();
    void search();
    void addPatient();
    void editPatient();
    void deactivatePatient();

private:
    QLineEdit *searchEdit = nullptr;
    QTableWidget *table = nullptr;
};
