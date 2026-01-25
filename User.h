#ifndef USER_H
#define USER_H

#include <string>
#include <iostream>

const int MAX_LOGIN_ATTEMPTS = 5;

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

public:
    User();
    User(int id, std::string fullName, std::string email, std::string password, std::string role, std::string phone);
    virtual ~User() = default;

    virtual bool login(const std::string& inputEmail, const std::string& inputPassword);
    void logout();
    void updateProfile(const std::string& newName, const std::string& newPhone);
    bool resetPassword(const std::string& inputEmail);

    int getId() const;
    std::string getFullName() const;
    std::string getEmail() const;
    std::string getPhone() const;
    std::string getRole() const;
    std::string getStatus() const;

    void setPassword(const std::string& newPassword);
    void setStatus(const std::string& newStatus);
    void displayProfile() const;
};

#endif // USER_H