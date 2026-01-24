#ifndef MEMBER_H
#define MEMBER_H

#include "User.h"
#include "Book.h"
#include "Loan.h"
#include "Reservation.h"
#include <string>
#include <vector>

// Constants
const int MAX_BORROWED_BOOKS = 5;

class Member : public User {
public:
    // Constructors
    Member();
    Member(int id, std::string fullName, std::string email, std::string password,
           std::string phone, std::string mssv, std::string dob, std::string gender,
           std::string address);
    ~Member() override = default;

    // Core Actions - Full Implementation
    bool borrowBook(Book& book, int loanId);
    bool returnBook(Loan& loan, Book& book);
    bool reserveBook(Book& book, int reservationId);
    bool cancelReservation(Reservation& reservation);

    // Checking methods
    bool canBorrow() const;  // Kiểm tra có thể mượn thêm không
    bool hasOverdueBooks() const;
    int getBorrowedCount() const;

    // Getters for Member-specific fields
    std::string getMssv() const;
    std::string getDob() const;
    std::string getGender() const;
    std::string getAddress() const;
    std::string getMemberCode() const;
    std::vector<Loan> getBorrowedBooks() const;
    std::vector<Reservation> getReservations() const;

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
    
    // Tracking borrowed books and reservations
    std::vector<Loan> activeLoans;
    std::vector<Reservation> activeReservations;
};

#endif // MEMBER_H
