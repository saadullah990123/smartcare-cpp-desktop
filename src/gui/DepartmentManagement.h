#pragma once

#include <QWidget>

class QLineEdit;
class QTableWidget;

class DepartmentManagement : public QWidget
{
    Q_OBJECT
public:
    explicit DepartmentManagement(QWidget *parent = nullptr);

private slots:
    void refresh();
    void search();
    void addDepartment();
    void editDepartment();
    void deactivateDepartment();

private:
    QLineEdit *searchEdit = nullptr;
    QTableWidget *table = nullptr;
};
