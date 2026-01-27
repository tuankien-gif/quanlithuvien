#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <vector>

class Book {
private:
    int bookId;
    std::string title;
    std::string author;
    std::string category;
    int publishYear;
    int quantity;
    int availableQuantity;
    std::vector<int> reservedBy;

public:
    Book();
    Book(int id, std::string title, std::string author,
        std::string category, int publishYear, int quantity);

    // Getters
    int getBookId() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    std::string getCategory() const;
    int getPublishYear() const;
    int getQuantity() const;
    int getAvailableQuantity() const;
    std::vector<int> getReservedBy() const;

    // Setters
    void setTitle(const std::string& newTitle);
    void setAuthor(const std::string& newAuthor);
    void setCategory(const std::string& newCategory);
    void setPublishYear(int year);
    void setQuantity(int newQuantity);
    void setAvailableQuantity(int newAvailable);

    // Operations
    bool isAvailable() const;
    bool borrowBook();
    bool returnBook();
    bool reserveBook(int memberId);
    bool cancelReservation(int memberId);
    bool isReservedBy(int memberId) const;
    void notifyReservations();

    // Display
    void displayInfo() const;
    void displayShortInfo() const;
};

#endif // BOOK_H