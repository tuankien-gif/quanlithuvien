#include "Admin.h"
#include <iostream>

Admin::Admin() : User() {
    role = "Admin";
}

Admin::Admin(int id, std::string fullName, std::string email,
    std::string password, std::string phone)
    : User(id, fullName, email, password, "Admin", phone) {
}

bool Admin::addBook(Book* book) {
    // Sử dụng getFullName() thay vì truy cập trực tiếp
    std::cout << "Admin " << this->getFullName() << " added a book." << std::endl;
    return true;
}

bool Admin::removeBook(int bookId) {
    std::cout << "Admin " << this->getFullName() << " removed book ID: " << bookId << std::endl;
    return true;
}

void Admin::displayProfile() const {
    User::displayProfile();
    std::cout << "Admin privileges: Full system access." << std::endl;
}