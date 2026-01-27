#ifndef LIBRARY_SYSTEM_H
#define LIBRARY_SYSTEM_H

#include <vector>
#include <string>
#include "Book.h"
#include "User.h"
#include "Loan.h"

// Forward declarations
class Member;
class Admin;

class LibrarySystem {
private:
    std::vector<User*> users;
    std::vector<Book> books;
    std::vector<Loan> loans;
    std::vector<std::string> notifications;
    User* currentUser;
    int nextUserId;
    int nextBookId;
    int nextLoanId;

public:
    LibrarySystem();
    ~LibrarySystem();

    // User management
    bool registerMember(const std::string& fullName, const std::string& email,
        const std::string& password, const std::string& phone,
        const std::string& mssv, const std::string& dob,
        const std::string& gender, const std::string& address);
    bool login(const std::string& email, const std::string& password);
    bool forgotPassword(const std::string& email);
    bool resetPasswordWithToken(const std::string& email, const std::string& token,
        const std::string& newPassword);
    void logout();

    // Book operations
    std::vector<Book*> searchBooks(const std::string& keyword);
    std::vector<Book*> getAllBooks() const;

    // Borrow/Return operations
    bool requestBorrowBook(int bookId);
    bool requestReturnBook(int bookId);
    bool reserveBook(int bookId);
    bool cancelReservation(int bookId);
    std::vector<int> getBorrowedBookIds() const;
    std::vector<int> getReservedBookIds() const;

    // Loan management
    std::vector<Loan> getPendingLoans() const;
    std::vector<Loan> getOverdueLoans() const;
    std::vector<Loan> getMemberLoans(int memberId) const;
    bool approveBorrowRequest(int loanId);
    bool rejectBorrowRequest(int loanId);
    bool approveReturnRequest(int loanId);
    bool rejectReturnRequest(int loanId);
    bool processLateFees(int memberId);

    // Profile management
    bool updateCurrentUserInfo(const std::string& newName, const std::string& newPhone,
        const std::string& newAddress, const std::string& newGender,
        const std::string& newDob);
    bool payLateFee(double amount);

    // Book management (Admin)
    bool addBook(const std::string& title, const std::string& author,
        const std::string& category, int publishYear, int quantity);
    bool deleteBook(int bookId);
    bool updateBookQuantity(int bookId, int newQuantity);
    bool updateBookInfo(int bookId, const std::string& title,
        const std::string& author, const std::string& category,
        int publishYear);

    // Notification system
    void addNotification(const std::string& message);
    std::vector<std::string> getNotifications() const;
    void clearNotifications();

    // Getters
    User* getCurrentUser() const;
    Book* getBookById(int bookId) const;
    Member* getMemberById(int memberId) const;
    Loan* getLoanById(int loanId);
    bool isAdminLoggedIn() const;
    bool isMemberLoggedIn() const;

    // Helper methods
    Book* findBookById(int bookId);
    Member* findMemberById(int memberId) const;
    User* findUserByEmail(const std::string& email) const;

    // Utility methods
    std::string getCurrentDate() const;
    int getNextBookId();
    int getNextLoanId();

    // Initialize
    void initializeSampleData();
    void checkOverdueBooks();
    void sendNotifications();

    // Statistics
    int getTotalBooks() const;
    int getTotalMembers() const;
    int getTotalLoans() const;
    int getActiveLoans() const;
    double getTotalLateFees() const;

private:
    bool isEmailExists(const std::string& email) const;
    bool validateBookData(const std::string& title, const std::string& author,
        const std::string& category, int publishYear, int quantity) const;
};

#endif // LIBRARY_SYSTEM_H