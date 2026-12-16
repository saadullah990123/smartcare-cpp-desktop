#pragma once

#include "User.h"

class Admin : public User
{
public:
    Admin();
    QString roleName() const override;
};
