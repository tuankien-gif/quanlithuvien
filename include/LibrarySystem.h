#ifndef LIBRARYSYSTEM_H
#define LIBRARYSYSTEM_H

#include <vector>
#include <string>
#include "Book.h"
#include "User.h"
#include "Loan.h"

/*
 * LỚP LIBRARYSYSTEM - Người 4 & 5 phụ trách
 * NGƯỜI 4: Từ dòng 1 đến dòng "// === PHẦN CỦA NGƯỜI 5 ==="
 * NGƯỜI 5: Từ dòng "// === PHẦN CỦA NGƯỜI 5 ===" đến hết file
 *
 * Mô tả: Lớp chính điều khiển toàn bộ hệ thống
 */

class LibrarySystem {
private:
    std::vector<Book> books;      // Danh sách sách
    std::vector<User> users;      // Danh sách người dùng
    std::vector<Loan> loans;      // Danh sách phiếu mượn
    User* currentUser;            // Người dùng hiện tại (nullptr nếu chưa đăng nhập)
    std::vector<int> cart;        // Giỏ mượn tạm thời

    // Bộ đếm ID tự động tăng
    int nextBookId;
    int nextUserId;
    int nextLoanId;

    // File operations - Chỉ được gọi từ constructor/destructor
    void loadData();
    void saveData();

    // Helper functions - NGƯỜI 5 triển khai
    void initializeSampleData(); // Khởi tạo dữ liệu mẫu

public:
    // Constructor & Destructor
    LibrarySystem();   // NGƯỜI 5: Tự động gọi loadData()
    ~LibrarySystem();  // NGƯỜI 5: Tự động gọi saveData()

    // ========================
    // PHẦN CỦA NGƯỜI 4
    // ========================

    // === QUẢN LÝ ĐĂNG NHẬP/ĐĂNG KÝ ===
    bool registerUser();          // Đăng ký tài khoản mới
    bool login();                 // Đăng nhập
    void logout();                // Đăng xuất

    // === TÌM KIẾM VÀ XEM SÁCH ===
    void searchBooks();           // Tìm kiếm sách theo từ khóa
    void viewBooksByCategory();   // Xem sách theo thể loại
    void sortBooks();             // Sắp xếp sách (A-Z, năm, độ phổ biến)
    void viewBookDetails(int bookId); // Xem chi tiết sách

    // === QUẢN LÝ GIỎ MƯỢN ===
    void addToCart(int bookId);   // Thêm sách vào giỏ
    void viewCart();              // Xem giỏ mượn
    void updateCart();            // Cập nhật giỏ (xóa, thay đổi số lượng)

    // === MƯỢN/TRẢ SÁCH ===
    void borrowBooks();           // Gửi yêu cầu mượn sách trong giỏ
    void requestReturn(int bookId); // Yêu cầu trả sách

    // === LỊCH SỬ VÀ THEO DÕI ===
    void viewBorrowingHistory();  // Xem lịch sử mượn
    void cancelPendingLoan(int loanId); // Hủy phiếu mượn đang chờ

    // === QUẢN LÝ TÀI KHOẢN ===
    void updateProfile();         // Cập nhật thông tin cá nhân
    void changePassword();        // Đổi mật khẩu
    void forgotPassword();        // Quên mật khẩu

    // === MENU HIỂN THỊ ===
    void showReaderMenu();        // Hiển thị menu cho độc giả

    // ========================
    // PHẦN CỦA NGƯỜI 5
    // ========================

    // === QUẢN LÝ SÁCH (THỦ THƯ) ===
    void addBook();               // Thêm sách mới
    void editBook(int bookId);    // Sửa thông tin sách
    void deleteBook(int bookId);  // Xóa sách
    void updateBookCopies(int bookId); // Cập nhật số lượng sách

    // === QUẢN LÝ PHIẾU MƯỢN (THỦ THƯ) ===
    void approveBorrowRequests(); // Duyệt yêu cầu mượn
    void processReturn();         // Xử lý trả sách
    void viewOverdueLoans();      // Xem danh sách quá hạn

    // === BÁO CÁO THỐNG KÊ ===
    void viewStatistics();        // Xem thống kê hệ thống
    void generateReport();        // Tạo báo cáo

    // === MENU THỦ THƯ ===
    void showLibrarianMenu();     // Hiển thị menu cho thủ thư

    // === TIỆN ÍCH HỆ THỐNG ===
    // Helper functions - Tìm kiếm
    Book* findBookById(int bookId);
    User* findUserById(int userId);
    User* findUserByUsername(const std::string& username);
    Loan* findLoanById(int loanId);

    // Helper functions - Lấy danh sách
    std::vector<Loan> getUserLoans(int userId);
    std::vector<Loan> getPendingLoans();
    std::vector<Book> getAvailableBooks();

    // Getter functions
    User* getCurrentUser() const { return currentUser; }
    bool isUserLoggedIn() const { return currentUser != nullptr; }
    int getBookCount() const { return books.size(); }
    int getUserCount() const { return users.size(); }
    int getLoanCount() const { return loans.size(); }

    // Validation functions
    bool isValidBookId(int bookId) const;
    bool isValidUserId(int userId) const;
};

#endif
