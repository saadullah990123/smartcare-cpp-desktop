#pragma once

#include <QWidget>

class QLineEdit;
class QTableWidget;

class DoctorManagement : public QWidget
{
    Q_OBJECT
public:
    explicit DoctorManagement(QWidget *parent = nullptr);

private slots:
    void refresh();
    void search();
    void addDoctor();
    void editDoctor();
    void deactivateDoctor();

private:
    QLineEdit *searchEdit = nullptr;
    QTableWidget *table = nullptr;
};
