#include "User.h"
#include "HashUtil.h"
#include <iostream>

User::User() : userId(0), role("Guest"), status("Active"), failedLoginAttempts(0) {}

User::User(int id, std::string name, std::string mail, std::string pass,
    std::string userRole, std::string phoneNumber)
    : userId(id), fullName(name), email(mail), role(userRole),
    phone(phoneNumber), status("Active"), failedLoginAttempts(0) {
    this->password = HashUtil::simpleHash(pass);
}

bool User::login(const std::string& inputEmail, const std::string& inputPassword) {
    if (this->status == "Locked") {
        std::cout << "Account is locked due to too many failed login attempts." << std::endl;
        return false;
    }

    std::string hashedInput = HashUtil::simpleHash(inputPassword);
    if (this->email == inputEmail && this->password == hashedInput) {
        this->failedLoginAttempts = 0;
        std::cout << "Login successful. Welcome, " << this->fullName << "!" << std::endl;
        return true;
    }

    this->failedLoginAttempts++;
    std::cout << "Login failed. Invalid credentials. Attempts: "
        << this->failedLoginAttempts << "/" << MAX_LOGIN_ATTEMPTS << std::endl;

    if (this->failedLoginAttempts >= MAX_LOGIN_ATTEMPTS) {
        this->status = "Locked";
        std::cout << "Account has been locked due to too many failed attempts." << std::endl;
    }

    return false;
}

bool User::resetPassword(const std::string& inputEmail) {
    if (this->email == inputEmail) {
        std::cout << "Password reset link sent to: " << inputEmail << std::endl;
        return true;
    }
    std::cout << "Email not found." << std::endl;
    return false;
}

void User::logout() {
    std::cout << "User " << this->fullName << " has logged out." << std::endl;
}

void User::updateProfile(const std::string& newName, const std::string& newPhone) {
    if (!newName.empty()) {
        this->fullName = newName;
    }
    if (!newPhone.empty()) {
        this->phone = newPhone;
    }
    std::cout << "Profile updated successfully." << std::endl;
}

int User::getId() const { return userId; }
std::string User::getFullName() const { return fullName; }
std::string User::getEmail() const { return email; }
std::string User::getPhone() const { return phone; }
std::string User::getRole() const { return role; }
std::string User::getStatus() const { return status; }

void User::setPassword(const std::string& newPassword) {
    this->password = HashUtil::simpleHash(newPassword);
}

void User::setStatus(const std::string& newStatus) {
    this->status = newStatus;
}

void User::displayProfile() const {
    std::cout << "=== USER PROFILE ===" << std::endl;
    std::cout << "ID: " << userId << std::endl;
    std::cout << "Name: " << fullName << std::endl;
    std::cout << "Email: " << email << std::endl;
    std::cout << "Phone: " << phone << std::endl;
    std::cout << "Role: " << role << std::endl;
    std::cout << "Status: " << status << std::endl;
    std::cout << "====================" << std::endl;
}