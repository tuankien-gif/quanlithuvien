#include "Book.h"
#include <iostream>

// Initialize static constants
const std::string Book::AVAILABLE = "Available";
const std::string Book::UNAVAILABLE = "Unavailable";

Book::Book() : bookId(0), publishYear(0), quantity(0), status(AVAILABLE) {}

Book::Book(int id, std::string title, std::string author, std::string category,
    int publishYear, int quantity)
    : bookId(id), title(title), author(author), category(category),
    publishYear(publishYear), quantity(quantity) {
    updateStatus();
}

int Book::getBookId() const { return bookId; }
std::string Book::getTitle() const { return title; }
std::string Book::getAuthor() const { return author; }
std::string Book::getCategory() const { return category; }
int Book::getPublishYear() const { return publishYear; }
int Book::getQuantity() const { return quantity; }
std::string Book::getStatus() const { return status; }

void Book::setTitle(const std::string& newTitle) {
    this->title = newTitle;
}

void Book::setAuthor(const std::string& newAuthor) {
    this->author = newAuthor;
}

void Book::setCategory(const std::string& newCategory) {
    this->category = newCategory;
}

void Book::setPublishYear(int year) {
    this->publishYear = year;
}

void Book::setQuantity(int newQuantity) {
    this->quantity = newQuantity;
    updateStatus();
}

bool Book::isAvailable() const {
    return status == AVAILABLE && quantity > 0;
}

bool Book::borrowBook() {
    if (quantity > 0) {
        quantity--;
        updateStatus();
        return true;
    }
    return false;
}

bool Book::returnBook() {
    quantity++;
    updateStatus();
    return true;
}

void Book::updateStatus() {
    status = (quantity > 0) ? AVAILABLE : UNAVAILABLE;
}

void Book::displayInfo() const {
    std::cout << "=== BOOK INFO ===" << std::endl;
    std::cout << "ID: " << bookId << std::endl;
    std::cout << "Title: " << title << std::endl;
    std::cout << "Author: " << author << std::endl;
    std::cout << "Category: " << category << std::endl;
    std::cout << "Year: " << publishYear << std::endl;
    std::cout << "Quantity: " << quantity << std::endl;
    std::cout << "Status: " << status << std::endl;
    std::cout << "=================" << std::endl;
}