#pragma once

#include <QDate>
#include <QTime>
#include <vector>

class Schedule
{
public:
    Schedule();

    int id() const;
    int doctorId() const;
    QDate date() const;
    QTime startTime() const;
    QTime endTime() const;
    int slotDurationMinutes() const;
    bool isActive() const;

    void setId(int id);
    void setDoctorId(int doctorId);
    void setDate(const QDate &date);
    void setStartTime(const QTime &startTime);
    void setEndTime(const QTime &endTime);
    void setSlotDurationMinutes(int minutes);
    void setActive(bool isActive);

    bool validate() const;
    bool isWithinSchedule(const QDate &date, const QTime &time) const;
    std::vector<QTime> availableSlots() const;

private:
    int id_ = 0;
    int doctorId_ = 0;
    QDate date_;
    QTime startTime_;
    QTime endTime_;
    int slotDurationMinutes_ = 30;
    bool isActive_ = true;
};
