#include "Member.h"
#include <iostream>
#include <algorithm>

Member::Member() : User(), memberCode(""), mssv(""), dateOfBirth(""),
gender(""), address(""), totalLateFee(0.0), resetToken("") {
    this->role = "Member";
}

Member::Member(int id, std::string name, std::string mail, std::string pass,
    std::string phoneNumber, std::string studentId, std::string dob,
    std::string sex, std::string addr)
    : User(id, name, mail, pass, "Member", phoneNumber),
    mssv(studentId), dateOfBirth(dob), gender(sex), address(addr),
    totalLateFee(0.0), resetToken("") {
    this->memberCode = "MEM-" + std::to_string(id);
}

// Getters
std::string Member::getMssv() const { return mssv; }
std::string Member::getDob() const { return dateOfBirth; }
std::string Member::getGender() const { return gender; }
std::string Member::getAddress() const { return address; }
std::string Member::getMemberCode() const { return memberCode; }
std::vector<int> Member::getBorrowedBookIds() const { return borrowedBookIds; }
std::vector<int> Member::getReservedBookIds() const { return reservedBookIds; }
double Member::getTotalLateFee() const { return totalLateFee; }
std::string Member::getResetToken() const { return resetToken; }

// Setters
void Member::setAddress(const std::string& newAddress) {
    this->address = newAddress;
}

void Member::setMssv(const std::string& newMssv) {
    this->mssv = newMssv;
}

void Member::setResetToken(const std::string& token) {
    this->resetToken = token;
}

void Member::addLateFee(double fee) {
    this->totalLateFee += fee;
}

void Member::clearLateFee() {
    this->totalLateFee = 0.0;
}

// Operations
bool Member::canBorrowMoreBooks() const {
    return static_cast<int>(borrowedBookIds.size()) < MAX_BORROWED_BOOKS;
}

void Member::addBorrowedBook(int bookId) {
    if (std::find(borrowedBookIds.begin(), borrowedBookIds.end(), bookId) == borrowedBookIds.end()) {
        borrowedBookIds.push_back(bookId);
    }
}

void Member::removeBorrowedBook(int bookId) {
    auto it = std::find(borrowedBookIds.begin(), borrowedBookIds.end(), bookId);
    if (it != borrowedBookIds.end()) {
        borrowedBookIds.erase(it);
    }
}

void Member::addReservedBook(int bookId) {
    if (std::find(reservedBookIds.begin(), reservedBookIds.end(), bookId) == reservedBookIds.end()) {
        reservedBookIds.push_back(bookId);
    }
}

void Member::removeReservedBook(int bookId) {
    auto it = std::find(reservedBookIds.begin(), reservedBookIds.end(), bookId);
    if (it != reservedBookIds.end()) {
        reservedBookIds.erase(it);
    }
}

bool Member::resetPasswordWithToken(const std::string& token, const std::string& newPassword) {
    if (resetToken == token) {
        setPassword(newPassword);
        resetToken = "";
        std::cout << "Dat lai mat khau thanh cong!" << std::endl;
        return true;
    }
    std::cout << "Token khong hop le hoac da het han." << std::endl;
    return false;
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
    std::cout << "Ma thanh vien: " << memberCode << std::endl;
    std::cout << "MSSV: " << mssv << std::endl;
    std::cout << "Ngay sinh: " << dateOfBirth << std::endl;
    std::cout << "Gioi tinh: " << gender << std::endl;
    std::cout << "Dia chi: " << address << std::endl;
    std::cout << "Sach dang muon: " << borrowedBookIds.size() << "/" << MAX_BORROWED_BOOKS << std::endl;
    std::cout << "Sach dat truoc: " << reservedBookIds.size() << std::endl;
    if (totalLateFee > 0) {
        std::cout << "Tong phi phat: " << totalLateFee << " VND" << std::endl;
    }
}

void Member::displayBorrowingStatus() const {
    std::cout << "=== TINH TRANG MUON SACH ===" << std::endl;
    std::cout << "Sach dang muon (" << borrowedBookIds.size() << "):" << std::endl;
    for (int bookId : borrowedBookIds) {
        std::cout << "  - ID: " << bookId << std::endl;
    }
    std::cout << "Sach dat truoc (" << reservedBookIds.size() << "):" << std::endl;
    for (int bookId : reservedBookIds) {
        std::cout << "  - ID: " << bookId << std::endl;
    }
    std::cout << "===========================" << std::endl;
}