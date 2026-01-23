#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <iostream>

/*
 * LỚP BOOK - Người 1 phụ trách
 * Mô tả: Đại diện cho một cuốn sách trong thư viện
 * Cần triển khai: Tất cả các phương thức dưới đây
 */

class Book {
private:
    int id;                    // Mã sách duy nhất
    std::string title;         // Tên sách
    std::string author;        // Tác giả
    std::string category;      // Thể loại
    int year;                  // Năm xuất bản
    int totalCopies;           // Tổng số bản
    int availableCopies;       // Số bản có sẵn
    std::string description;   // Mô tả
    std::string publisher;     // Nhà xuất bản

public:
    // CONSTRUCTOR - Khởi tạo sách với đầy đủ thông tin
    Book(int id, const std::string& title, const std::string& author,
        const std::string& category, int year, int copies,
        const std::string& desc, const std::string& publisher);

    // === GETTERS - Lấy thông tin sách ===
    int getId() const { return id; }
    std::string getTitle() const { return title; }
    std::string getAuthor() const { return author; }
    std::string getCategory() const { return category; }
    int getYear() const { return year; }
    int getAvailableCopies() const { return availableCopies; }
    std::string getStatus() const {
        return (availableCopies > 0) ? "Available" : "All borrowed";
    }
    std::string getDescription() const { return description; }
    std::string getPublisher() const { return publisher; }
    int getTotalCopies() const { return totalCopies; }

    // === SETTERS - Cập nhật thông tin sách ===
    void setTitle(const std::string& title) { this->title = title; }
    void setAuthor(const std::string& author) { this->author = author; }
    void setCategory(const std::string& category) { this->category = category; }
    void setYear(int year) { this->year = year; }
    void setPublisher(const std::string& publisher) { this->publisher = publisher; }
    void setDescription(const std::string& description) { this->description = description; }

    // === METHODS - Các phương thức nghiệp vụ ===
    bool borrowBook();     // Mượn sách: giảm availableCopies, trả về true nếu thành công
    void returnBook();     // Trả sách: tăng availableCopies
    void updateCopies(int newTotal); // Cập nhật tổng số bản (điều chỉnh availableCopies)
    void displayInfo() const; // Hiển thị thông tin chi tiết sách
};

#endif
