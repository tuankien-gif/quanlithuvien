#include "User.h"
#include "HashUtil.h"
#include "config.h"
#include <iostream>

User::User() : userId(0), role("Guest"), status("Active"),
failedLoginAttempts(0), lastLoginDate("") {
}

User::User(int id, std::string name, std::string mail, std::string pass,
    std::string userRole, std::string phoneNumber)
    : userId(id), fullName(name), email(mail), role(userRole),
    phone(phoneNumber), status("Active"), failedLoginAttempts(0),
    lastLoginDate("") {
    this->password = HashUtil::simpleHash(pass);
}

bool User::login(const std::string& inputEmail, const std::string& inputPassword) {
    if (this->status == "Locked") {
        std::cout << "Tai khoan bi khoa do nhieu lan dang nhap that bai." << std::endl;
        return false;
    }

    std::string hashedInput = HashUtil::simpleHash(inputPassword);
    if (this->email == inputEmail && this->password == hashedInput) {
        this->failedLoginAttempts = 0;
        this->lastLoginDate = getCurrentDateTime();
        std::cout << "Dang nhap thanh cong. Chao mung " << this->fullName << "!" << std::endl;
        return true;
    }

    this->failedLoginAttempts++;
    std::cout << "Dang nhap that bai. Thu: " << this->failedLoginAttempts
        << "/" << MAX_LOGIN_ATTEMPTS << std::endl;
    if (this->failedLoginAttempts >= MAX_LOGIN_ATTEMPTS) {
        this->status = "Locked";
        std::cout << "Tai khoan da bi khoa." << std::endl;
    }
    return false;
}

bool User::resetPassword(const std::string& inputEmail) {
    if (this->email == inputEmail) {
        std::string token = generateResetToken();
        std::cout << "Link reset mat khau da gui den: " << inputEmail << std::endl;
        std::cout << "Token cua ban: " << token << std::endl;
        return true;
    }
    std::cout << "Email khong ton tai." << std::endl;
    return false;
}

bool User::resetPasswordWithToken(const std::string& token, const std::string& newPassword) {
    // Base class implementation
    std::cout << "Reset password with token not implemented for base User class." << std::endl;
    return false;
}

std::string User::generateResetToken() {
    return HashUtil::generateToken();
}

void User::logout() {
    std::cout << "Nguoi dung " << this->fullName << " da dang xuat." << std::endl;
}

void User::updateProfile(const std::string& newName, const std::string& newPhone) {
    if (!newName.empty()) this->fullName = newName;
    if (!newPhone.empty()) this->phone = newPhone;
    std::cout << "Cap nhat thong tin thanh cong." << std::endl;
}

// Getters
int User::getId() const { return userId; }
std::string User::getFullName() const { return fullName; }
std::string User::getEmail() const { return email; }
std::string User::getPhone() const { return phone; }
std::string User::getRole() const { return role; }
std::string User::getStatus() const { return status; }
std::string User::getLastLoginDate() const { return lastLoginDate; }

// Setters
void User::setPassword(const std::string& newPassword) {
    this->password = HashUtil::simpleHash(newPassword);
}

void User::setStatus(const std::string& newStatus) {
    this->status = newStatus;
}

void User::setLastLoginDate(const std::string& date) {
    this->lastLoginDate = date;
}

void User::displayProfile() const {
    std::cout << "=== THONG TIN NGUOI DUNG ===" << std::endl;
    std::cout << "ID: " << userId << std::endl;
    std::cout << "Ho ten: " << fullName << std::endl;
    std::cout << "Email: " << email << std::endl;
    std::cout << "So dien thoai: " << phone << std::endl;
    std::cout << "Vai tro: " << role << std::endl;
    std::cout << "Trang thai: " << status << std::endl;
    if (!lastLoginDate.empty()) {
        std::cout << "Lan dang nhap cuoi: " << lastLoginDate << std::endl;
    }
    std::cout << "==========================" << std::endl;
}