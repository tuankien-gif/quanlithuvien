#include "Book.h"

Book::Book()
{
    bookId = 0;         // mặc định
    quantity = 0;       // chưa có sách
    status = AVAILABLE; // trạng thái ban đầu
}

Book::Book(int id, string ten, string tGia, string tLoai, string nhaXuatBan, int namXuatBan, int Sluong, string viTri)
{
    bookId = id;                                     // mã sách
    title = ten;                                     // tên sách
    author = tGia;                                   // tác giả
    category = tLoai;                                // thể loại
    publisher = nhaXuatBan;                          // NXB
    publishYear = namXuatBan;                        // năm XB
    quantity = Sluong;                               // số lượng
    location = viTri;                                // vị trí
    status = (Sluong > 0) ? AVAILABLE : UNAVAILABLE; // xét trạng thái
}

int Book::getBookId()
{
    return bookId;
}

string Book::getTitle()
{
    return title;
}

int Book::getQuantity()
{
    return quantity;
}

bookStatus Book::getStatus()
{
    return status;
}

bool Book::isAvailable() // kiểm tra xem sách có thể mượn không
{
    return status == AVAILABLE && quantity > 0;
}

void Book::borrowBook()
{
    if (isAvailable()) // nếu mượn được
    {
        quantity--; // giảm số lượng
        if (quantity == 0)
            status = UNAVAILABLE; // hết sách
    }
}

void Book::returnBook()
{
    quantity++;         // tăng số lượng
    status = AVAILABLE; // cập nhật trạng thái
}
