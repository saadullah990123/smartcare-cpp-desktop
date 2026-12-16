#include "Schedule.h"

#include <vector>

Schedule::Schedule() = default;

int Schedule::id() const { return id_; }
int Schedule::doctorId() const { return doctorId_; }
QDate Schedule::date() const { return date_; }
QTime Schedule::startTime() const { return startTime_; }
QTime Schedule::endTime() const { return endTime_; }
int Schedule::slotDurationMinutes() const { return slotDurationMinutes_; }
bool Schedule::isActive() const { return isActive_; }

void Schedule::setId(int id) { id_ = id; }
void Schedule::setDoctorId(int doctorId) { doctorId_ = doctorId; }
void Schedule::setDate(const QDate &date) { date_ = date; }
void Schedule::setStartTime(const QTime &startTime) { startTime_ = startTime; }
void Schedule::setEndTime(const QTime &endTime) { endTime_ = endTime; }
void Schedule::setSlotDurationMinutes(int minutes) { slotDurationMinutes_ = minutes > 0 ? minutes : 30; }
void Schedule::setActive(bool isActive) { isActive_ = isActive; }

bool Schedule::validate() const
{
    return doctorId_ > 0
        && date_.isValid()
        && startTime_.isValid()
        && endTime_.isValid()
        && startTime_ < endTime_
        && slotDurationMinutes_ > 0;
}

bool Schedule::isWithinSchedule(const QDate &date, const QTime &time) const
{
    return isActive_ && validate()
        && date == date_
        && time >= startTime_
        && time < endTime_;
}

std::vector<QTime> Schedule::availableSlots() const
{
    std::vector<QTime> slotList;
    if (!validate()) {
        return slotList;
    }

    QTime slot = startTime_;
    while (slot < endTime_) {
        slotList.push_back(slot);
        slot = slot.addSecs(slotDurationMinutes_ * 60);
    }
    return slotList;
}
