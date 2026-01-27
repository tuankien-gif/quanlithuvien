#ifndef LOAN_H
#define LOAN_H

#include <string>

class Loan {
private:
    int loanId;
    int memberId;
    int bookId;
    std::string borrowDate;
    std::string dueDate;
    std::string returnDate;
    std::string status;
    std::string requestType;
    std::string approvalStatus;
    double lateFee;

public:
    Loan();
    Loan(int id, int memberId, int bookId,
        const std::string& borrowDate = "",
        const std::string& dueDate = "");

    // Getters
    int getLoanId() const;
    int getMemberId() const;
    int getBookId() const;
    std::string getBorrowDate() const;
    std::string getDueDate() const;
    std::string getReturnDate() const;
    std::string getStatus() const;
    std::string getRequestType() const;
    std::string getApprovalStatus() const;
    double getLateFee() const;

    // Setters
    void setReturnDate(const std::string& date);
    void setStatus(const std::string& newStatus);
    void setRequestType(const std::string& type);
    void setApprovalStatus(const std::string& status);
    void setLateFee(double fee);

    // Utilities
    bool isOverdue() const;
    int calculateOverdueDays() const;
    double calculateLateFee(double feePerDay = 5000.0) const;
    void approve();
    void reject();
    void markAsReturned();

    // Display
    void displayInfo() const;
};

#endif // LOAN_H