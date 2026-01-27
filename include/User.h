#ifndef USER_H
#define USER_H

#include <string>
#include <iostream>


class User {
protected:
    int userId;
    std::string fullName;
    std::string email;
    std::string phone;
    std::string password;
    std::string role;
    std::string status;
    int failedLoginAttempts;
    std::string lastLoginDate;

public:
    User();
    User(int id, std::string fullName, std::string email, std::string password,
        std::string role, std::string phone);
    virtual ~User() {}

    // Virtual functions
    virtual bool login(const std::string& inputEmail, const std::string& inputPassword);
    virtual void logout();
    virtual void updateProfile(const std::string& newName, const std::string& newPhone);
    virtual bool resetPassword(const std::string& inputEmail);
    virtual bool resetPasswordWithToken(const std::string& token, const std::string& newPassword);
    virtual std::string generateResetToken();

    // Getters
    int getId() const;
    std::string getFullName() const;
    std::string getEmail() const;
    std::string getPhone() const;
    std::string getRole() const;
    std::string getStatus() const;
    std::string getLastLoginDate() const;

    // Setters
    void setPassword(const std::string& newPassword);
    void setStatus(const std::string& newStatus);
    void setLastLoginDate(const std::string& date);

    // Display
    virtual void displayProfile() const;
};

#endif // USER_H