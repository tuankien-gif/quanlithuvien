#include "../include/User.h"
#include "../include/HashUtil.h"
#include <iostream>

// Default Constructor
User::User() : userId(0), role("Guest"), status("Active"), failedLoginAttempts(0) {}

// Parameterized Constructor
User::User(int id, std::string name, std::string mail, std::string pass, std::string userRole, std::string phoneNumber)
    : userId(id), fullName(name), email(mail), role(userRole), phone(phoneNumber), status("Active"), failedLoginAttempts(0) {
    // Hash password before storage
    this->password = HashUtil::simpleHash(pass);
}

// Login Logic with Hashing and Anti-Brute-Force
bool User::login(const std::string& inputEmail, const std::string& inputPassword) {
    // Check if account is locked
    if (this->status == "Locked") {
        std::cout << "Account is locked due to too many failed login attempts." << std::endl;
        return false;
    }

    std::string hashedInput = HashUtil::simpleHash(inputPassword);
    if (this->email == inputEmail && this->password == hashedInput) {
        // Reset failed attempts on successful login
        this->failedLoginAttempts = 0;
        std::cout << "Login successful. Welcome, " << this->fullName << "!" << std::endl;
        return true;
    }

    // Increment failed attempts
    this->failedLoginAttempts++;
    std::cout << "Login failed. Invalid credentials. Attempts: " 
              << this->failedLoginAttempts << "/" << MAX_LOGIN_ATTEMPTS << std::endl;

    // Lock account if exceeded max attempts
    if (this->failedLoginAttempts >= MAX_LOGIN_ATTEMPTS) {
        this->status = "Locked";
        std::cout << "Account has been locked due to too many failed attempts." << std::endl;
    }

    return false;
}

// Forgot Password - Stub implementation
bool User::resetPassword(const std::string& inputEmail) {
    if (this->email == inputEmail) {
        // In real app: generate token, send email
        std::cout << "Password reset link sent to: " << inputEmail << std::endl;
        return true;
    }
    std::cout << "Email not found." << std::endl;
    return false;
}

// Logout Logic
void User::logout() {
    std::cout << "User " << this->fullName << " has logged out." << std::endl;
}

// Update Profile Logic
void User::updateProfile(const std::string& newName, const std::string& newPhone) {
    if (!newName.empty()) {
        this->fullName = newName;
    }
    if (!newPhone.empty()) {
        this->phone = newPhone;
    }
    std::cout << "Profile updated successfully." << std::endl;
}

// Getters
int User::getId() const { return userId; }
std::string User::getFullName() const { return fullName; }
std::string User::getEmail() const { return email; }
std::string User::getPhone() const { return phone; }
std::string User::getRole() const { return role; }
std::string User::getStatus() const { return status; }

// Setters
void User::setPassword(const std::string& newPassword) {
    this->password = HashUtil::simpleHash(newPassword);
}

// WARNING: Direct status manipulation should be restricted.
// In production, this should only be called by Admin or through secure unlock flow.
void User::setStatus(const std::string& newStatus) {
    this->status = newStatus;
}
