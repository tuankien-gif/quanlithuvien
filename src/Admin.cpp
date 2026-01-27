#include "Admin.h"
#include <iostream>

Admin::Admin() : User() {
    role = "Admin";
}

Admin::Admin(int id, std::string fullName, std::string email,
    std::string password, std::string phone)
    : User(id, fullName, email, password, "Admin", phone) {
}

void Admin::displayProfile() const {
    User::displayProfile();
    std::cout << "Quyen han: Quan tri vien (toan quyen)" << std::endl;
}