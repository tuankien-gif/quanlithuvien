#ifndef MEMBER_H
#define MEMBER_H

#include "User.h"
#include "Book.h"
#include <string>
#include <vector>

const int MAX_BORROWED_BOOKS = 5;

class Member : public User {
private:
    std::string memberCode;
    std::string mssv;
    std::string dateOfBirth;
    std::string gender;
    std::string address;
    std::vector<int> borrowedBookIds;

public:
    Member();
    Member(int id, std::string fullName, std::string email, std::string password,
        std::string phone, std::string mssv, std::string dob, std::string gender,
        std::string address);

    bool borrowBook(Book& book);
    bool returnBook(Book& book);
    bool reserveBook(Book& book);

    bool canBorrow() const;
    bool hasOverdueBooks() const;
    int getBorrowedCount() const;

    std::string getMssv() const;
    std::string getDob() const;
    std::string getGender() const;
    std::string getAddress() const;
    std::string getMemberCode() const;
    std::vector<int> getBorrowedBookIds() const;

    void setAddress(const std::string& newAddress);
    void setMssv(const std::string& newMssv);

    void updateFullProfile(const std::string& newName, const std::string& newPhone,
        const std::string& newAddress, const std::string& newGender,
        const std::string& newDob);

    void displayProfile() const;
};

#endif // MEMBER_H