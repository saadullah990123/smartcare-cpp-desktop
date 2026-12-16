#pragma once

#include "../models/QueueManager.h"

#include <QWidget>

class QComboBox;
class QTableWidget;

class QueueManagement : public QWidget
{
    Q_OBJECT
public:
    explicit QueueManagement(QWidget *parent = nullptr);

private slots:
    void enqueue();
    void dequeue();
    void refresh();

private:
    QueueManager queue_;
    QComboBox *patientCombo = nullptr;
    QTableWidget *table = nullptr;
};
