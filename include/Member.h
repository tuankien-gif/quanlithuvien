#ifndef MEMBER_H
#define MEMBER_H

#include "User.h"
#include <vector>

class Member : public User {
private:
    std::string memberCode;
    std::string mssv;
    std::string dateOfBirth;
    std::string gender;
    std::string address;
    std::vector<int> borrowedBookIds;
    std::vector<int> reservedBookIds;
    double totalLateFee;
    std::string resetToken;

public:
    static const int MAX_BORROWED_BOOKS = 5;

    Member();
    Member(int id, std::string fullName, std::string email, std::string password,
        std::string phone, std::string mssv, std::string dob, std::string gender,
        std::string address);

    // Getters
    std::string getMssv() const;
    std::string getDob() const;
    std::string getGender() const;
    std::string getAddress() const;
    std::string getMemberCode() const;
    std::vector<int> getBorrowedBookIds() const;
    std::vector<int> getReservedBookIds() const;
    double getTotalLateFee() const;
    std::string getResetToken() const;

    // Setters
    void setAddress(const std::string& newAddress);
    void setMssv(const std::string& newMssv);
    void setResetToken(const std::string& token);
    void addLateFee(double fee);
    void clearLateFee();

    // Operations
    bool canBorrowMoreBooks() const;
    void addBorrowedBook(int bookId);
    void removeBorrowedBook(int bookId);
    void addReservedBook(int bookId);
    void removeReservedBook(int bookId);
    bool resetPasswordWithToken(const std::string& token, const std::string& newPassword) override;

    // Profile update
    void updateFullProfile(const std::string& newName, const std::string& newPhone,
        const std::string& newAddress, const std::string& newGender,
        const std::string& newDob);

    // Display
    void displayProfile() const override;
    void displayBorrowingStatus() const;
};

#endif // MEMBER_H