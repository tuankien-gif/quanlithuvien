#include "../include/Member.h"
#include <iostream>
#include <algorithm>

// Default Constructor
Member::Member() 
    : User(), memberCode(""), mssv(""), dateOfBirth(""), gender(""), address("") {
    this->role = "Member";
}

// Parameterized Constructor
Member::Member(int id, std::string name, std::string mail, std::string pass,
               std::string phoneNumber, std::string studentId, std::string dob, 
               std::string sex, std::string addr)
    : User(id, name, mail, pass, "Member", phoneNumber), 
      mssv(studentId), dateOfBirth(dob), gender(sex), address(addr) {
    // Generate memberCode based on id
    this->memberCode = "MEM-" + std::to_string(id);
}

// Borrow a book - Full implementation
bool Member::borrowBook(Book& book, int loanId) {
    std::cout << "--- Borrow Request ---" << std::endl;
    std::cout << "Member: " << this->fullName << " (MSSV: " << this->mssv << ")" << std::endl;
    std::cout << "Book: " << book.getTitle() << std::endl;

    // Kiểm tra tài khoản có bị khóa không
    if (this->status == "Locked") {
        std::cout << "Error: Your account is locked. Cannot borrow." << std::endl;
        return false;
    }

    // Kiểm tra có sách quá hạn không
    if (hasOverdueBooks()) {
        std::cout << "Error: You have overdue books. Please return them first." << std::endl;
        return false;
    }

    // Kiểm tra giới hạn mượn sách
    if (!canBorrow()) {
        std::cout << "Error: You have reached the maximum limit of " << MAX_BORROWED_BOOKS << " books." << std::endl;
        return false;
    }

    // Kiểm tra sách có sẵn không
    if (!book.checkAvailability()) {
        std::cout << "Error: Book '" << book.getTitle() << "' is not available." << std::endl;
        return false;
    }

    // Tạo Loan và giảm số lượng sách
    Loan newLoan(loanId, this->userId, book.getBookId(), std::time(nullptr));
    book.decreaseQuantity();
    activeLoans.push_back(newLoan);

    std::cout << "Success! Book borrowed successfully." << std::endl;
    std::cout << "Due date: 14 days from now." << std::endl;
    std::cout << "Current borrowed books: " << getBorrowedCount() << "/" << MAX_BORROWED_BOOKS << std::endl;
    return true;
}

// Return a book - Full implementation
bool Member::returnBook(Loan& loan, Book& book) {
    std::cout << "--- Return Request ---" << std::endl;
    std::cout << "Member: " << this->fullName << std::endl;
    std::cout << "Book: " << book.getTitle() << std::endl;

    // Kiểm tra loan có thuộc về member này không
    if (loan.getMemberId() != this->userId) {
        std::cout << "Error: This loan does not belong to you." << std::endl;
        return false;
    }

    // Hoàn thành loan và tăng số lượng sách
    loan.completeLoan();
    book.increaseQuantity();

    // Xóa loan khỏi danh sách active
    activeLoans.erase(
        std::remove_if(activeLoans.begin(), activeLoans.end(),
            [&loan](const Loan& l) { return l.getLoanId() == loan.getLoanId(); }),
        activeLoans.end()
    );

    double fine = loan.getFine();
    if (fine > 0) {
        std::cout << "Note: You have a fine of " << fine << " VND for late return." << std::endl;
    }

    std::cout << "Success! Book returned successfully." << std::endl;
    return true;
}

// Reserve a book - Full implementation
bool Member::reserveBook(Book& book, int reservationId) {
    std::cout << "--- Reservation Request ---" << std::endl;
    std::cout << "Member: " << this->fullName << std::endl;
    std::cout << "Book: " << book.getTitle() << std::endl;

    // Kiểm tra tài khoản
    if (this->status == "Locked") {
        std::cout << "Error: Your account is locked. Cannot reserve." << std::endl;
        return false;
    }

    // Nếu sách có sẵn, không cần đặt trước
    if (book.checkAvailability()) {
        std::cout << "Info: Book is currently available. You can borrow it directly." << std::endl;
        return false;
    }

    // Tạo reservation
    Reservation newReservation(reservationId, this->userId, book.getBookId());
    activeReservations.push_back(newReservation);

    std::cout << "Success! Reservation created. You will be notified when the book is available." << std::endl;
    return true;
}

// Cancel a reservation
bool Member::cancelReservation(Reservation& reservation) {
    if (reservation.getMemberId() != this->userId) {
        std::cout << "Error: This reservation does not belong to you." << std::endl;
        return false;
    }

    reservation.cancelReservation();

    // Xóa khỏi danh sách active
    activeReservations.erase(
        std::remove_if(activeReservations.begin(), activeReservations.end(),
            [&reservation](const Reservation& r) { 
                return r.getReservationId() == reservation.getReservationId(); 
            }),
        activeReservations.end()
    );

    return true;
}

// Check if member can borrow more books
bool Member::canBorrow() const {
    return getBorrowedCount() < MAX_BORROWED_BOOKS;
}

// Check if member has any overdue books
bool Member::hasOverdueBooks() const {
    for (const auto& loan : activeLoans) {
        if (loan.isOverdue()) {
            return true;
        }
    }
    return false;
}

// Get count of currently borrowed books
int Member::getBorrowedCount() const {
    return static_cast<int>(activeLoans.size());
}

// Getters
std::string Member::getMssv() const { return mssv; }
std::string Member::getDob() const { return dateOfBirth; }
std::string Member::getGender() const { return gender; }
std::string Member::getAddress() const { return address; }
std::string Member::getMemberCode() const { return memberCode; }
std::vector<Loan> Member::getBorrowedBooks() const { return activeLoans; }
std::vector<Reservation> Member::getReservations() const { return activeReservations; }

// Setters
void Member::setAddress(const std::string& newAddress) {
    this->address = newAddress;
}

void Member::setMssv(const std::string& newMssv) {
    this->mssv = newMssv;
}

// Extended profile update
void Member::updateFullProfile(const std::string& newName, const std::string& newPhone,
                               const std::string& newAddress, const std::string& newGender,
                               const std::string& newDob) {
    // Use base class method for common fields
    this->updateProfile(newName, newPhone);
    
    // Update Member-specific fields (only if non-empty)
    if (!newAddress.empty()) {
        this->address = newAddress;
    }
    if (!newGender.empty()) {
        this->gender = newGender;
    }
    if (!newDob.empty()) {
        this->dateOfBirth = newDob;
    }
}
