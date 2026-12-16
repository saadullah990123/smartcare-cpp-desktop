#include "Department.h"

Department::Department() = default;

Department::Department(int id, const QString &name,
                       const QString &description, bool isActive)
    : id_(id),
      name_(name),
      description_(description),
      isActive_(isActive)
{
}

int Department::id() const { return id_; }
QString Department::name() const { return name_; }
QString Department::description() const { return description_; }
bool Department::isActive() const { return isActive_; }

void Department::setId(int id) { id_ = id; }
void Department::setName(const QString &name) { name_ = name.trimmed(); }
void Department::setDescription(const QString &description) { description_ = description.trimmed(); }
void Department::setActive(bool isActive) { isActive_ = isActive; }
bool Department::validate() const { return !name_.trimmed().isEmpty(); }
