#include "Member.h"
#include <iostream>
#include <algorithm>

Member::Member()
    : User(), memberCode(""), mssv(""), dateOfBirth(""), gender(""), address("") {
    this->role = "Member";
}

Member::Member(int id, std::string name, std::string mail, std::string pass,
    std::string phoneNumber, std::string studentId, std::string dob,
    std::string sex, std::string addr)
    : User(id, name, mail, pass, "Member", phoneNumber),
    mssv(studentId), dateOfBirth(dob), gender(sex), address(addr) {
    this->memberCode = "MEM-" + std::to_string(id);
}

bool Member::borrowBook(Book& book) {
    std::cout << "--- Borrow Request ---" << std::endl;
    std::cout << "Member: " << this->fullName << " (MSSV: " << this->mssv << ")" << std::endl;
    std::cout << "Book: " << book.getTitle() << std::endl;

    if (this->status == "Locked") {
        std::cout << "Error: Your account is locked. Cannot borrow." << std::endl;
        return false;
    }

    if (!canBorrow()) {
        std::cout << "Error: You have reached the maximum limit of " << MAX_BORROWED_BOOKS << " books." << std::endl;
        return false;
    }

    if (!book.isAvailable()) {
        std::cout << "Error: Book is not available." << std::endl;
        return false;
    }

    if (book.borrowBook()) {
        borrowedBookIds.push_back(book.getBookId());
        std::cout << "Success! Book borrowed successfully." << std::endl;
        return true;
    }

    return false;
}

bool Member::returnBook(Book& book) {
    std::cout << "--- Return Request ---" << std::endl;
    std::cout << "Member: " << this->fullName << std::endl;
    std::cout << "Book: " << book.getTitle() << std::endl;

    auto it = std::find(borrowedBookIds.begin(), borrowedBookIds.end(), book.getBookId());
    if (it == borrowedBookIds.end()) {
        std::cout << "Error: You haven't borrowed this book." << std::endl;
        return false;
    }

    book.returnBook();
    borrowedBookIds.erase(it);
    std::cout << "Success! Book returned successfully." << std::endl;
    return true;
}

bool Member::reserveBook(Book& book) {
    std::cout << "--- Reservation Request ---" << std::endl;
    std::cout << "Member: " << this->fullName << std::endl;
    std::cout << "Book: " << book.getTitle() << std::endl;

    if (this->status == "Locked") {
        std::cout << "Error: Your account is locked. Cannot reserve." << std::endl;
        return false;
    }

    if (book.isAvailable()) {
        std::cout << "Info: Book is currently available. You can borrow it directly." << std::endl;
        return false;
    }

    std::cout << "Success! Reservation created. You will be notified when the book is available." << std::endl;
    return true;
}

bool Member::canBorrow() const {
    return borrowedBookIds.size() < MAX_BORROWED_BOOKS;
}

bool Member::hasOverdueBooks() const {
    return false;
}

int Member::getBorrowedCount() const {
    return static_cast<int>(borrowedBookIds.size());
}

std::string Member::getMssv() const { return mssv; }
std::string Member::getDob() const { return dateOfBirth; }
std::string Member::getGender() const { return gender; }
std::string Member::getAddress() const { return address; }
std::string Member::getMemberCode() const { return memberCode; }
std::vector<int> Member::getBorrowedBookIds() const { return borrowedBookIds; }

void Member::setAddress(const std::string& newAddress) {
    this->address = newAddress;
}

void Member::setMssv(const std::string& newMssv) {
    this->mssv = newMssv;
}

void Member::updateFullProfile(const std::string& newName, const std::string& newPhone,
    const std::string& newAddress, const std::string& newGender,
    const std::string& newDob) {
    this->updateProfile(newName, newPhone);
    if (!newAddress.empty()) this->address = newAddress;
    if (!newGender.empty()) this->gender = newGender;
    if (!newDob.empty()) this->dateOfBirth = newDob;
}

void Member::displayProfile() const {
    User::displayProfile();
    std::cout << "Member Code: " << memberCode << std::endl;
    std::cout << "MSSV: " << mssv << std::endl;
    std::cout << "Date of Birth: " << dateOfBirth << std::endl;
    std::cout << "Gender: " << gender << std::endl;
    std::cout << "Address: " << address << std::endl;
    std::cout << "Borrowed Books: " << borrowedBookIds.size() << "/" << MAX_BORROWED_BOOKS << std::endl;
}