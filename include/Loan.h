#ifndef LOAN_H
#define LOAN_H

#include <string>
#include <vector>

/*
 * LỚP LOAN - Người 3 phụ trách
 * Mô tả: Đại diện cho phiếu mượn sách
 * Quan trọng: Cần xử lý đúng các trạng thái và ngày tháng
 */

enum class LoanStatus {
    PENDING,    // Chờ duyệt
    APPROVED,   // Đã duyệt
    BORROWED,   // Đang mượn
    RETURNED,   // Đã trả
    OVERDUE,    // Quá hạn
    CANCELLED   // Đã hủy
};

class Loan {
private:
    int loanId;               // Mã phiếu mượn
    int userId;               // Mã người mượn
    std::vector<int> bookIds; // Danh sách mã sách mượn
    std::string borrowDate;   // Ngày mượn (dd/mm/yyyy)
    std::string dueDate;      // Ngày hẹn trả (dd/mm/yyyy)
    std::string returnDate;   // Ngày trả thực tế
    LoanStatus status;        // Trạng thái
    int fineAmount;           // Tiền phạt (nếu có)

public:
    // CONSTRUCTOR
    Loan(int id, int userId, const std::vector<int>& bookIds,
        const std::string& borrowDate, int loanDays = 14);

    // === GETTERS ===
    int getId() const { return loanId; }
    int getUserId() const { return userId; }
    std::vector<int> getBookIds() const { return bookIds; }
    std::string getBorrowDate() const { return borrowDate; }
    std::string getDueDate() const { return dueDate; }
    std::string getReturnDate() const { return returnDate; }
    LoanStatus getStatus() const { return status; }
    int getFineAmount() const { return fineAmount; }

    // Chuyển đổi trạng thái sang chuỗi
    std::string getStatusString() const;

    // === QUẢN LÝ TRẠNG THÁI ===
    void approve();                      // Duyệt phiếu mượn
    void markAsBorrowed();               // Đánh dấu đã mượn
    void markAsReturned(const std::string& returnDate); // Đánh dấu đã trả
    void cancel();                       // Hủy phiếu mượn
    void markAsOverdue();                // Đánh dấu quá hạn

    // === KIỂM TRA ===
    bool isPending() const { return status == LoanStatus::PENDING; }
    bool isOverdue(const std::string& currentDate) const; // Kiểm tra quá hạn

    // === TÍNH TOÁN ===
    void calculateFine(const std::string& currentDate, int finePerDay = 5000);

    // === HIỂN THỊ ===
    void displayInfo() const;

    // === TIỆN ÍCH XỬ LÝ NGÀY ===
    static bool isValidDate(const std::string& date); // Kiểm tra định dạng dd/mm/yyyy
    static int daysBetween(const std::string& date1, const std::string& date2);
    static std::string getCurrentDate(); // Lấy ngày hiện tại
};

#endif
