#pragma once

#include <QWidget>

class QTableWidget;
class QComboBox;

class ScheduleManagement : public QWidget
{
    Q_OBJECT
public:
    explicit ScheduleManagement(QWidget *parent = nullptr);

private slots:
    void addSchedule();
    void deactivateSchedule();
    void refresh();

private:
    QComboBox *doctorCombo = nullptr;
    QTableWidget *table = nullptr;
};
