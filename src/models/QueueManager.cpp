#include "QueueManager.h"

void QueueManager::enqueuePatient(int patientId)
{
    if (patientId > 0) {
        patientQueue_.push_back(patientId);
    }
}

bool QueueManager::dequeuePatient()
{
    if (patientQueue_.empty()) {
        return false;
    }
    patientQueue_.pop_front();
    return true;
}

std::optional<int> QueueManager::getNextPatient() const
{
    if (patientQueue_.empty()) {
        return std::nullopt;
    }
    return patientQueue_.front();
}

int QueueManager::getQueueSize() const
{
    return static_cast<int>(patientQueue_.size());
}

void QueueManager::clear()
{
    patientQueue_.clear();
}

std::vector<int> QueueManager::snapshot() const
{
    return std::vector<int>(patientQueue_.begin(), patientQueue_.end());
}
