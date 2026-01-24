#ifndef USER_H
#define USER_H

#include <string>
#include <iostream>

// Security constant
const int MAX_LOGIN_ATTEMPTS = 5;

class User {
public:
    // Constructors
    User();
    User(int id, std::string fullName, std::string email, std::string password, std::string role, std::string phone);
    virtual ~User() = default;

    // Core Actions
    virtual bool login(const std::string& inputEmail, const std::string& inputPassword);
    void logout();
    void updateProfile(const std::string& newName, const std::string& newPhone);
    bool resetPassword(const std::string& inputEmail); // For "Forgot Password" use case

    // Getters
    int getId() const;
    std::string getFullName() const;
    std::string getEmail() const;
    std::string getPhone() const;
    std::string getRole() const;
    std::string getStatus() const;

    // Setters
    void setPassword(const std::string& newPassword);
    void setStatus(const std::string& newStatus);

protected: // Protected so derived classes (Member) can access if needed
    int userId;
    std::string fullName;
    std::string email;
    std::string phone;
    std::string password;
    std::string role;   // e.g., "Member", "Admin"
    std::string status; // e.g., "Active", "Locked"
    int failedLoginAttempts; // For anti-brute-force
};

#endif // USER_H
