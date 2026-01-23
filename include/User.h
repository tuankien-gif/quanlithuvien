#ifndef USER_H
#define USER_H

#include <string>
#include <vector>

/*
 * LỚP USER - Người 2 phụ trách
 * Mô tả: Đại diện cho người dùng hệ thống (độc giả/thủ thư)
 * Lưu ý: Cần triển khai đúng các phương thức để các lớp khác gọi
 */

class User {
private:
    int id;                      // Mã người dùng
    std::string username;        // Tên đăng nhập (email/MSSV)
    std::string password;        // Mật khẩu (lưu dạng plain text - chỉ demo)
    std::string fullName;        // Họ và tên
    std::string studentId;       // MSSV (nếu là độc giả)
    std::string dob;             // Ngày sinh
    std::string gender;          // Giới tính
    std::string address;         // Địa chỉ
    std::string phone;           // Số điện thoại
    std::string email;           // Email
    bool isLibrarian;            // true: thủ thư, false: độc giả
    std::vector<int> borrowedBooks;  // Danh sách mã sách đang mượn
    std::vector<int> pendingLoans;   // Danh sách phiếu mượn chờ duyệt

public:
    // CONSTRUCTORS
    // Constructor cho độc giả
    User(int id, const std::string& username, const std::string& password,
        const std::string& fullName, const std::string& studentId,
        const std::string& dob, const std::string& gender,
        const std::string& address, const std::string& phone,
        const std::string& email);

    // Constructor cho thủ thư
    User(int id, const std::string& username, const std::string& password,
        const std::string& fullName);

    // === GETTERS ===
    int getId() const { return id; }
    std::string getUsername() const { return username; }
    std::string getFullName() const { return fullName; }
    std::string getStudentId() const { return studentId; }
    std::string getEmail() const { return email; }
    std::string getPhone() const { return phone; }
    std::string getAddress() const { return address; }
    bool getIsLibrarian() const { return isLibrarian; }
    std::vector<int> getBorrowedBooks() const { return borrowedBooks; }
    int getBorrowedCount() const { return borrowedBooks.size(); }

    // === XÁC THỰC VÀ BẢO MẬT ===
    bool authenticate(const std::string& inputPassword) const;
    void changePassword(const std::string& newPassword);

    // === QUẢN LÝ SÁCH MƯỢN ===
    bool canBorrowMore() const;  // Kiểm tra có thể mượn thêm không (tối đa 5)
    void addBorrowedBook(int bookId);
    void removeBorrowedBook(int bookId);
    bool hasBookBorrowed(int bookId) const;

    // === QUẢN LÝ PHIẾU MƯỢN ===
    void addPendingLoan(int loanId);
    void removePendingLoan(int loanId);
    bool hasPendingLoan(int loanId) const;

    // === CẬP NHẬT THÔNG TIN ===
    void updateProfile(const std::string& newFullName, const std::string& newDob,
        const std::string& newGender, const std::string& newAddress,
        const std::string& newPhone);

    // === HIỂN THỊ ===
    void displayInfo() const;

    // === TIỆN ÍCH ===
    static bool isValidEmail(const std::string& email);  // Kiểm tra định dạng email
    static bool isValidPhone(const std::string& phone);  // Kiểm tra định dạng số điện thoại
};

#endif
