#pragma once

#include <QString>

class Department
{
public:
    Department();
    Department(int id, const QString &name, const QString &description, bool isActive);

    int id() const;
    QString name() const;
    QString description() const;
    bool isActive() const;

    void setId(int id);
    void setName(const QString &name);
    void setDescription(const QString &description);
    void setActive(bool isActive);
    bool validate() const;

private:
    int id_ = 0;
    QString name_;
    QString description_;
    bool isActive_ = true;
};
