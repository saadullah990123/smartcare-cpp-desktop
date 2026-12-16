#pragma once

#include <deque>
#include <optional>
#include <vector>

class QueueManager
{
public:
    void enqueuePatient(int patientId);
    bool dequeuePatient();
    std::optional<int> getNextPatient() const;
    int getQueueSize() const;
    void clear();
    std::vector<int> snapshot() const;

private:
    std::deque<int> patientQueue_;
};
