#pragma once
#include <string>
using namespace std;

enum bookStatus
{
    AVAILABLE,   // có thể mượn
    UNAVAILABLE, // không thể mượn
    HIDDEN       // ẩn / ngừng sử dụng
};
class Book
{
private:
    int bookId;        // mã sách
    string title;      // tên sách
    string author;     // tác giả
    string category;   // thể loại
    string publisher;  // nhà xuất bản
    int publishYear;   // năm xuất bản
    int quantity;      // số lượng
    string location;   // vị trí trong thư viện
    bookStatus status; // trạng thái sách

public:
    // constructor
    Book();
    Book(int id, string ten, string tGia, string tLoai, string nhaXuatBan, int namXuatBan, int Sluong, string loc);

    // get - set
    int getBookId();
    string getTitle();
    int getQuantity();
    bookStatus getStatus();

    // functions
    bool isAvailable(); // kiểm tra có mượn được không
    void borrowBook();  // mượn sách
    void returnBook();  // trả sách
};
