#ifndef BOOK_H
#define BOOK_H

#include <string>

class Book 
{
public:
    Book();
    ~Book() = default;

    void updateInfo();

    int bookId;
    std::string title;
    std::string author;
    std::string category;
    std::string publisher;
    int publishYear;
    int quantity;
    std::string location;
    std::string status; 
};

#endif // BOOK_H
