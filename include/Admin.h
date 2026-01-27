#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"

class Admin : public User {
public:
    Admin();
    Admin(int id, std::string fullName, std::string email,
        std::string password, std::string phone);
    void displayProfile() const override;
};

#endif // ADMIN_H