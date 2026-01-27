#include "Book.h"
#include <iostream>
#include <algorithm>

Book::Book() : bookId(0), publishYear(0), quantity(0), availableQuantity(0) {}

Book::Book(int id, std::string title, std::string author,
    std::string category, int publishYear, int quantity)
    : bookId(id), title(title), author(author), category(category),
    publishYear(publishYear), quantity(quantity), availableQuantity(quantity) {
}

// Getters
int Book::getBookId() const { return bookId; }
std::string Book::getTitle() const { return title; }
std::string Book::getAuthor() const { return author; }
std::string Book::getCategory() const { return category; }
int Book::getPublishYear() const { return publishYear; }
int Book::getQuantity() const { return quantity; }
int Book::getAvailableQuantity() const { return availableQuantity; }
std::vector<int> Book::getReservedBy() const { return reservedBy; }

// Setters
void Book::setTitle(const std::string& newTitle) { this->title = newTitle; }
void Book::setAuthor(const std::string& newAuthor) { this->author = newAuthor; }
void Book::setCategory(const std::string& newCategory) { this->category = newCategory; }
void Book::setPublishYear(int year) { this->publishYear = year; }

void Book::setQuantity(int newQuantity) {
    if (newQuantity >= 0) {
        this->quantity = newQuantity;
        if (this->availableQuantity > newQuantity) {
            this->availableQuantity = newQuantity;
        }
    }
}

void Book::setAvailableQuantity(int newAvailable) {
    if (newAvailable >= 0 && newAvailable <= this->quantity) {
        this->availableQuantity = newAvailable;
    }
}

bool Book::isAvailable() const {
    return availableQuantity > 0;
}

bool Book::borrowBook() {
    if (availableQuantity > 0) {
        availableQuantity--;
        return true;
    }
    return false;
}

bool Book::returnBook() {
    if (availableQuantity < quantity) {
        availableQuantity++;
        if (!reservedBy.empty() && availableQuantity > 0) {
            notifyReservations();
        }
        return true;
    }
    return false;
}

bool Book::reserveBook(int memberId) {
    if (isReservedBy(memberId)) {
        return false;
    }

    if (availableQuantity <= 0) {
        reservedBy.push_back(memberId);
        return true;
    }
    return false;
}

bool Book::cancelReservation(int memberId) {
    auto it = std::find(reservedBy.begin(), reservedBy.end(), memberId);
    if (it != reservedBy.end()) {
        reservedBy.erase(it);
        return true;
    }
    return false;
}

bool Book::isReservedBy(int memberId) const {
    return std::find(reservedBy.begin(), reservedBy.end(), memberId) != reservedBy.end();
}

void Book::notifyReservations() {
    if (!reservedBy.empty() && availableQuantity > 0) {
        std::cout << "Thong bao: Sach \"" << title << "\" da co san cho "
            << reservedBy.size() << " nguoi dat truoc." << std::endl;
        reservedBy.clear();
    }
}

void Book::displayInfo() const {
    std::cout << "=== THONG TIN SACH ===" << std::endl;
    std::cout << "ID: " << bookId << std::endl;
    std::cout << "Ten sach: " << title << std::endl;
    std::cout << "Tac gia: " << author << std::endl;
    std::cout << "The loai: " << category << std::endl;
    std::cout << "Nam xuat ban: " << publishYear << std::endl;
    std::cout << "Tong so luong: " << quantity << std::endl;
    std::cout << "Co san: " << availableQuantity << std::endl;
    std::cout << "So nguoi dat truoc: " << reservedBy.size() << std::endl;
    std::cout << "=====================" << std::endl;
}

void Book::displayShortInfo() const {
    std::cout << "ID: " << bookId << " | "
        << title << " (" << author << ") | "
        << "Co san: " << availableQuantity << "/" << quantity;
    if (!reservedBy.empty()) {
        std::cout << " | " << reservedBy.size() << " nguoi dat truoc";
    }
    std::cout << std::endl;
}