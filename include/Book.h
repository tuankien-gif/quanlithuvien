#ifndef BOOK_H
#define BOOK_H

#include <string>

class Book {
private:
    int id;
    std::string title;
    std::string author;
    std::string category;
    int year;
    int totalCopies;
    int availableCopies;
    std::string description;
    std::string publisher;
    
public:
    // CONSTRUCTOR - Người 1 viết
    Book(int id, const std::string& title, const std::string& author, 
         const std::string& category, int year, int copies, 
         const std::string& desc, const std::string& publisher);
    
    // GETTERS - Người 1 viết
    int getId() const;
    std::string getTitle() const;
    // ... các hàm khác
};

#endif
