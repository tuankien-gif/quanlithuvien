#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <iostream>

class Book {
private:
    int bookId;
    std::string title;
    std::string author;
    std::string category;
    int publishYear;
    int quantity;
    std::string status;

public:
    // Constants
    static const std::string AVAILABLE;
    static const std::string UNAVAILABLE;

    // Constructors
    Book();
    Book(int id, std::string title, std::string author, std::string category,
        int publishYear, int quantity);

    // Getters
    int getBookId() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    std::string getCategory() const;
    int getPublishYear() const;
    int getQuantity() const;
    std::string getStatus() const;

    // Setters
    void setTitle(const std::string& newTitle);
    void setAuthor(const std::string& newAuthor);
    void setCategory(const std::string& newCategory);
    void setPublishYear(int year);
    void setQuantity(int newQuantity);

    // Business logic
    bool isAvailable() const;
    bool borrowBook();
    bool returnBook();
    void updateStatus();

    // Display
    void displayInfo() const;
};

#endif // BOOK_H