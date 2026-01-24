#ifndef MEMBER_H
#define MEMBER_H

#include "User.h"
#include <string>

class Member : public User {
public:
    // Constructors
    Member();
    Member(int id, std::string fullName, std::string email, std::string password,
           std::string phone, std::string mssv, std::string dob, std::string gender,
           std::string address);
    ~Member() override = default;

    // Core Actions
    bool borrowBook();
    bool returnBook();
    bool reserveBook();

    // Getters for Member-specific fields
    std::string getMssv() const;
    std::string getDob() const;
    std::string getGender() const;
    std::string getAddress() const;
    std::string getMemberCode() const;

    // Setters
    void setAddress(const std::string& newAddress);
    void setMssv(const std::string& newMssv);

    // Extended profile update (for Member-specific fields)
    void updateFullProfile(const std::string& newName, const std::string& newPhone,
                           const std::string& newAddress, const std::string& newGender,
                           const std::string& newDob);

protected:
    std::string memberCode;
    std::string mssv;        // Student ID
    std::string dateOfBirth; // Format: "YYYY-MM-DD"
    std::string gender;      // "Male", "Female", "Other"
    std::string address;
};

#endif // MEMBER_H
