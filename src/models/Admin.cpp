#include "Admin.h"

Admin::Admin()
    : User(UserRole::Admin)
{
}

QString Admin::roleName() const
{
    return QStringLiteral("Admin");
}
