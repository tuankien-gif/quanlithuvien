#include "LibrarySystem.h"
#include "Member.h"
#include "Admin.h"
#include "HashUtil.h"
#include "config.h"
#include <iostream>
#include <algorithm>
#include <cctype>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <limits>

// ========== CONSTRUCTOR & DESTRUCTOR ==========
LibrarySystem::LibrarySystem() : currentUser(nullptr), nextUserId(1),
nextBookId(1), nextLoanId(1) {
    initializeSampleData();
}

LibrarySystem::~LibrarySystem() {
    for (User* user : users) {
        delete user;
    }
}

// ========== USER MANAGEMENT ==========
bool LibrarySystem::registerMember(const std::string& fullName, const std::string& email,
    const std::string& password, const std::string& phone,
    const std::string& mssv, const std::string& dob,
    const std::string& gender, const std::string& address) {
    if (isEmailExists(email)) {
        std::cout << "Loi: Email da ton tai trong he thong." << std::endl;
        return false;
    }

    if (fullName.empty() || email.empty() || password.empty() ||
        mssv.empty() || dob.empty() || gender.empty()) {
        std::cout << "Loi: Vui long nhap day du thong tin bat buoc." << std::endl;
        return false;
    }

    if (email.find('@') == std::string::npos || email.find('.') == std::string::npos) {
        std::cout << "Loi: Email khong hop le." << std::endl;
        return false;
    }

    Member* newMember = new Member(nextUserId++, fullName, email, password,
        phone, mssv, dob, gender, address);
    users.push_back(newMember);

    std::cout << "\n=================================" << std::endl;
    std::cout << "DANG KY THANH CONG!" << std::endl;
    std::cout << "Chao mung " << fullName << " den voi thu vien!" << std::endl;
    std::cout << "Ma thanh vien cua ban: " << newMember->getMemberCode() << std::endl;
    std::cout << "=================================" << std::endl;

    addNotification("Thanh vien moi dang ky: " + fullName + " (" + email + ")");
    return true;
}

bool LibrarySystem::login(const std::string& email, const std::string& password) {
    User* user = findUserByEmail(email);

    if (user) {
        if (user->login(email, password)) {
            currentUser = user;

            if (isMemberLoggedIn()) {
                checkOverdueBooks();
            }

            return true;
        }
        return false;
    }

    // Admin login
    if (email == "admin@library.com" && password == "admin123") {
        Admin* admin = new Admin(0, "Quan Tri Vien", email, password, "0123456789");
        currentUser = admin;
        users.push_back(admin);
        std::cout << "Dang nhap admin thanh cong!" << std::endl;
        return true;
    }

    std::cout << "Loi: Tai khoan khong ton tai hoac sai mat khau." << std::endl;
    return false;
}

bool LibrarySystem::forgotPassword(const std::string& email) {
    User* user = findUserByEmail(email);

    if (user) {
        if (user->resetPassword(email)) {
            addNotification("Yeu cau reset mat khau cho: " + email);
            return true;
        }
    }

    std::cout << "Loi: Email khong ton tai trong he thong." << std::endl;
    return false;
}

bool LibrarySystem::resetPasswordWithToken(const std::string& email,
    const std::string& token,
    const std::string& newPassword) {
    User* user = findUserByEmail(email);

    if (user) {
        if (user->resetPasswordWithToken(token, newPassword)) {
            addNotification("Mat khau da duoc dat lai cho: " + email);
            return true;
        }
    }

    std::cout << "Loi: Khong the reset mat khau." << std::endl;
    return false;
}

void LibrarySystem::logout() {
    if (currentUser) {
        currentUser->logout();
        currentUser = nullptr;
    }
}

// ========== BOOK OPERATIONS ==========
std::vector<Book*> LibrarySystem::searchBooks(const std::string& keyword) {
    std::vector<Book*> results;

    for (Book& book : books) {
        std::string title = book.getTitle();
        std::string author = book.getAuthor();
        std::string category = book.getCategory();

        std::string lowerTitle = title;
        std::string lowerAuthor = author;
        std::string lowerCategory = category;
        std::string lowerKeyword = keyword;

        std::transform(lowerTitle.begin(), lowerTitle.end(), lowerTitle.begin(), ::tolower);
        std::transform(lowerAuthor.begin(), lowerAuthor.end(), lowerAuthor.begin(), ::tolower);
        std::transform(lowerCategory.begin(), lowerCategory.end(), lowerCategory.begin(), ::tolower);
        std::transform(lowerKeyword.begin(), lowerKeyword.end(), lowerKeyword.begin(), ::tolower);

        if (lowerTitle.find(lowerKeyword) != std::string::npos ||
            lowerAuthor.find(lowerKeyword) != std::string::npos ||
            lowerCategory.find(lowerKeyword) != std::string::npos) {
            results.push_back(&book);
        }
    }

    return results;
}

std::vector<Book*> LibrarySystem::getAllBooks() const {
    std::vector<Book*> allBooks;
    for (const Book& book : books) {
        allBooks.push_back(const_cast<Book*>(&book));
    }
    return allBooks;
}

// ========== BORROW/RETURN OPERATIONS ==========
bool LibrarySystem::requestBorrowBook(int bookId) {
    if (!currentUser) {
        std::cout << "Loi: Vui long dang nhap." << std::endl;
        return false;
    }

    if (!isMemberLoggedIn()) {
        std::cout << "Loi: Chi thanh vien moi duoc muon sach." << std::endl;
        return false;
    }

    Member* member = dynamic_cast<Member*>(currentUser);
    if (!member) {
        std::cout << "Loi: Khong the xac dinh thong tin thanh vien." << std::endl;
        return false;
    }

    if (!member->canBorrowMoreBooks()) {
        std::cout << "Loi: Ban da muon toi da " << Member::MAX_BORROWED_BOOKS
            << " quyen sach." << std::endl;
        return false;
    }

    Book* book = findBookById(bookId);
    if (!book) {
        std::cout << "Loi: Khong tim thay sach voi ID: " << bookId << std::endl;
        return false;
    }

    if (!book->isAvailable()) {
        std::cout << "Loi: Sach hien khong co san. Ban co the dat truoc." << std::endl;
        return false;
    }

    std::vector<int> borrowedIds = member->getBorrowedBookIds();
    if (std::find(borrowedIds.begin(), borrowedIds.end(), bookId) != borrowedIds.end()) {
        std::cout << "Loi: Ban da muon sach nay roi." << std::endl;
        return false;
    }

    Loan newLoan(nextLoanId++, member->getId(), bookId);
    loans.push_back(newLoan);

    if (isAdminLoggedIn()) {
        approveBorrowRequest(newLoan.getLoanId());
    }
    else {
        std::cout << "Yeu cau muon sach da duoc gui. Cho phe duyet tu quan tri vien." << std::endl;
        addNotification("Yeu cau muon sach ID " + std::to_string(bookId) +
            " tu thanh vien " + member->getFullName());
    }

    return true;
}

bool LibrarySystem::requestReturnBook(int bookId) {
    if (!currentUser) {
        std::cout << "Loi: Vui long dang nhap." << std::endl;
        return false;
    }

    if (!isMemberLoggedIn()) {
        std::cout << "Loi: Chi thanh vien moi duoc tra sach." << std::endl;
        return false;
    }

    Member* member = dynamic_cast<Member*>(currentUser);
    if (!member) {
        std::cout << "Loi: Khong the xac dinh thong tin thanh vien." << std::endl;
        return false;
    }

    Book* book = findBookById(bookId);
    if (!book) {
        std::cout << "Loi: Khong tim thay sach voi ID: " << bookId << std::endl;
        return false;
    }

    std::vector<int> borrowedIds = member->getBorrowedBookIds();
    if (std::find(borrowedIds.begin(), borrowedIds.end(), bookId) == borrowedIds.end()) {
        std::cout << "Loi: Ban khong muon sach nay." << std::endl;
        return false;
    }

    // Find the active loan for this book
    for (Loan& loan : loans) {
        if (loan.getBookId() == bookId && loan.getMemberId() == member->getId() &&
            loan.getStatus() == "Active") {

            loan.setRequestType("RETURN");
            loan.setApprovalStatus("PENDING");

            if (isAdminLoggedIn()) {
                approveReturnRequest(loan.getLoanId());
            }
            else {
                std::cout << "Yeu cau tra sach da duoc gui. Cho phe duyet tu quan tri vien." << std::endl;
                addNotification("Yeu cau tra sach ID " + std::to_string(bookId) +
                    " tu thanh vien " + member->getFullName());
            }

            return true;
        }
    }

    std::cout << "Loi: Khong tim thay thong tin muon sach." << std::endl;
    return false;
}

bool LibrarySystem::reserveBook(int bookId) {
    if (!currentUser) {
        std::cout << "Loi: Vui long dang nhap." << std::endl;
        return false;
    }

    if (!isMemberLoggedIn()) {
        std::cout << "Loi: Chi thanh vien moi duoc dat truoc sach." << std::endl;
        return false;
    }

    Member* member = dynamic_cast<Member*>(currentUser);
    if (!member) {
        std::cout << "Loi: Khong the xac dinh thong tin thanh vien." << std::endl;
        return false;
    }

    Book* book = findBookById(bookId);
    if (!book) {
        std::cout << "Loi: Khong tim thay sach voi ID: " << bookId << std::endl;
        return false;
    }

    if (book->isAvailable()) {
        std::cout << "Thong bao: Sach hien co san, ban co the muon ngay." << std::endl;
        return false;
    }

    if (book->reserveBook(member->getId())) {
        member->addReservedBook(bookId);
        std::cout << "Dat truoc sach thanh cong! Ban se duoc thong bao khi sach co san." << std::endl;
        addNotification("Thanh vien " + member->getFullName() + " dat truoc sach ID " +
            std::to_string(bookId));
        return true;
    }
    else {
        std::cout << "Loi: Ban da dat truoc sach nay roi." << std::endl;
        return false;
    }
}

bool LibrarySystem::cancelReservation(int bookId) {
    if (!currentUser || !isMemberLoggedIn()) {
        std::cout << "Loi: Vui long dang nhap voi tai khoan thanh vien." << std::endl;
        return false;
    }

    Member* member = dynamic_cast<Member*>(currentUser);
    if (!member) {
        std::cout << "Loi: Khong the xac dinh thong tin thanh vien." << std::endl;
        return false;
    }

    Book* book = findBookById(bookId);
    if (!book) {
        std::cout << "Loi: Khong tim thay sach voi ID: " << bookId << std::endl;
        return false;
    }

    if (book->cancelReservation(member->getId())) {
        member->removeReservedBook(bookId);
        std::cout << "Huy dat truoc thanh cong!" << std::endl;
        return true;
    }
    else {
        std::cout << "Loi: Ban chua dat truoc sach nay." << std::endl;
        return false;
    }
}

std::vector<int> LibrarySystem::getBorrowedBookIds() const {
    std::vector<int> borrowedIds;

    if (!currentUser || !isMemberLoggedIn()) {
        return borrowedIds;
    }

    Member* member = dynamic_cast<Member*>(currentUser);
    if (!member) return borrowedIds;

    return member->getBorrowedBookIds();
}

std::vector<int> LibrarySystem::getReservedBookIds() const {
    std::vector<int> reservedIds;

    if (!currentUser || !isMemberLoggedIn()) {
        return reservedIds;
    }

    Member* member = dynamic_cast<Member*>(currentUser);
    if (!member) return reservedIds;

    return member->getReservedBookIds();
}

// ========== LOAN MANAGEMENT ==========
std::vector<Loan> LibrarySystem::getPendingLoans() const {
    std::vector<Loan> pendingLoans;
    for (const Loan& loan : loans) {
        if (loan.getApprovalStatus() == "PENDING") {
            pendingLoans.push_back(loan);
        }
    }
    return pendingLoans;
}

std::vector<Loan> LibrarySystem::getOverdueLoans() const {
    std::vector<Loan> overdueLoans;
    for (const Loan& loan : loans) {
        if (loan.isOverdue()) {
            overdueLoans.push_back(loan);
        }
    }
    return overdueLoans;
}

std::vector<Loan> LibrarySystem::getMemberLoans(int memberId) const {
    std::vector<Loan> memberLoans;
    for (const Loan& loan : loans) {
        if (loan.getMemberId() == memberId) {
            memberLoans.push_back(loan);
        }
    }
    return memberLoans;
}

bool LibrarySystem::approveBorrowRequest(int loanId) {
    if (!isAdminLoggedIn()) {
        std::cout << "Loi: Chi quan tri vien moi duoc phe duyet." << std::endl;
        return false;
    }

    for (Loan& loan : loans) {
        if (loan.getLoanId() == loanId && loan.getApprovalStatus() == "PENDING" &&
            loan.getRequestType() == "BORROW") {

            Book* book = findBookById(loan.getBookId());
            Member* member = findMemberById(loan.getMemberId());

            if (book && member) {
                if (book->isAvailable() && member->canBorrowMoreBooks()) {
                    loan.approve();
                    book->borrowBook();
                    member->addBorrowedBook(loan.getBookId());

                    std::cout << "Da phe duyet yeu cau muon sach ID: " << loanId << std::endl;
                    addNotification("Yeu cau muon sach ID " + std::to_string(loanId) +
                        " da duoc phe duyet");
                    return true;
                }
                else {
                    std::cout << "Loi: Sach khong con hoac thanh vien da muon toi da." << std::endl;
                    return false;
                }
            }
        }
    }

    std::cout << "Loi: Khong tim thay yeu cau muon sach." << std::endl;
    return false;
}

bool LibrarySystem::rejectBorrowRequest(int loanId) {
    if (!isAdminLoggedIn()) {
        std::cout << "Loi: Chi quan tri vien moi duoc tu choi." << std::endl;
        return false;
    }

    for (Loan& loan : loans) {
        if (loan.getLoanId() == loanId && loan.getApprovalStatus() == "PENDING" &&
            loan.getRequestType() == "BORROW") {

            loan.reject();
            std::cout << "Da tu choi yeu cau muon sach ID: " << loanId << std::endl;
            addNotification("Yeu cau muon sach ID " + std::to_string(loanId) +
                " da bi tu choi");
            return true;
        }
    }

    std::cout << "Loi: Khong tim thay yeu cau muon sach." << std::endl;
    return false;
}

bool LibrarySystem::approveReturnRequest(int loanId) {
    if (!isAdminLoggedIn()) {
        std::cout << "Loi: Chi quan tri vien moi duoc phe duyet." << std::endl;
        return false;
    }

    for (Loan& loan : loans) {
        if (loan.getLoanId() == loanId && loan.getApprovalStatus() == "PENDING" &&
            loan.getRequestType() == "RETURN") {

            Book* book = findBookById(loan.getBookId());
            Member* member = findMemberById(loan.getMemberId());

            if (book && member) {
                loan.markAsReturned();
                book->returnBook();
                member->removeBorrowedBook(loan.getBookId());

                if (loan.getLateFee() > 0) {
                    member->addLateFee(loan.getLateFee());
                }

                std::cout << "Da phe duyet yeu cau tra sach ID: " << loanId << std::endl;
                addNotification("Yeu cau tra sach ID " + std::to_string(loanId) +
                    " da duoc phe duyet");
                return true;
            }
        }
    }

    std::cout << "Loi: Khong tim thay yeu cau tra sach." << std::endl;
    return false;
}

bool LibrarySystem::rejectReturnRequest(int loanId) {
    if (!isAdminLoggedIn()) {
        std::cout << "Loi: Chi quan tri vien moi duoc tu choi." << std::endl;
        return false;
    }

    for (Loan& loan : loans) {
        if (loan.getLoanId() == loanId && loan.getApprovalStatus() == "PENDING" &&
            loan.getRequestType() == "RETURN") {

            loan.setApprovalStatus("REJECTED");
            std::cout << "Da tu choi yeu cau tra sach ID: " << loanId << std::endl;
            addNotification("Yeu cau tra sach ID " + std::to_string(loanId) +
                " da bi tu choi");
            return true;
        }
    }

    std::cout << "Loi: Khong tim thay yeu cau tra sach." << std::endl;
    return false;
}

bool LibrarySystem::processLateFees(int memberId) {
    Member* member = findMemberById(memberId);
    if (!member) {
        std::cout << "Loi: Khong tim thay thanh vien." << std::endl;
        return false;
    }

    std::vector<Loan> memberLoans = getMemberLoans(memberId);
    double totalLateFee = 0.0;

    for (const Loan& loan : memberLoans) {
        if (loan.isOverdue() && loan.getStatus() == "Active") {
            totalLateFee += loan.calculateLateFee();
        }
    }

    if (totalLateFee > 0) {
        member->addLateFee(totalLateFee);
        std::cout << "Tong phi phat qua han: " << totalLateFee << " VND" << std::endl;
        return true;
    }

    return false;
}

// ========== PROFILE MANAGEMENT ==========
bool LibrarySystem::updateCurrentUserInfo(const std::string& newName,
    const std::string& newPhone,
    const std::string& newAddress,
    const std::string& newGender,
    const std::string& newDob) {
    if (!currentUser) {
        std::cout << "Loi: Chua dang nhap." << std::endl;
        return false;
    }

    if (isMemberLoggedIn()) {
        Member* member = dynamic_cast<Member*>(currentUser);
        if (member) {
            member->updateFullProfile(newName, newPhone, newAddress, newGender, newDob);
            addNotification("Thong tin thanh vien " + member->getFullName() + " da duoc cap nhat");
            return true;
        }
    }
    else {
        currentUser->updateProfile(newName, newPhone);
        return true;
    }

    return false;
}

bool LibrarySystem::payLateFee(double amount) {
    if (!currentUser || !isMemberLoggedIn()) {
        std::cout << "Loi: Vui long dang nhap voi tai khoan thanh vien." << std::endl;
        return false;
    }

    Member* member = dynamic_cast<Member*>(currentUser);
    if (!member) {
        std::cout << "Loi: Khong the xac dinh thong tin thanh vien." << std::endl;
        return false;
    }

    double currentFee = member->getTotalLateFee();

    if (amount <= 0) {
        std::cout << "Loi: So tien khong hop le." << std::endl;
        return false;
    }

    if (amount >= currentFee) {
        member->clearLateFee();
        std::cout << "Da thanh toan phi phat thanh cong!" << std::endl;
        addNotification("Thanh vien " + member->getFullName() +
            " da thanh toan phi phat: " + std::to_string(amount) + " VND");
        return true;
    }
    else {
        std::cout << "Loi: So tien thanh toan khong du." << std::endl;
        return false;
    }
}

// ========== BOOK MANAGEMENT (ADMIN) ==========
bool LibrarySystem::addBook(const std::string& title, const std::string& author,
    const std::string& category, int publishYear, int quantity) {
    if (!isAdminLoggedIn()) {
        std::cout << "Loi: Chi quan tri vien moi duoc them sach." << std::endl;
        return false;
    }

    if (!validateBookData(title, author, category, publishYear, quantity)) {
        return false;
    }

    Book newBook(nextBookId++, title, author, category, publishYear, quantity);
    books.push_back(newBook);

    std::cout << "Them sach thanh cong!" << std::endl;
    std::cout << "ID sach: " << newBook.getBookId() << std::endl;
    std::cout << "Ten sach: " << title << std::endl;

    addNotification("Sach moi duoc them: " + title);
    return true;
}

bool LibrarySystem::deleteBook(int bookId) {
    if (!isAdminLoggedIn()) {
        std::cout << "Loi: Chi quan tri vien moi duoc xoa sach." << std::endl;
        return false;
    }

    for (auto it = books.begin(); it != books.end(); ++it) {
        if (it->getBookId() == bookId) {
            for (const Loan& loan : loans) {
                if (loan.getBookId() == bookId &&
                    (loan.getStatus() == "Active" || loan.getApprovalStatus() == "PENDING")) {
                    std::cout << "Loi: Sach dang duoc muon hoac co yeu cau dang cho." << std::endl;
                    return false;
                }
            }

            std::string bookTitle = it->getTitle();
            books.erase(it);

            std::cout << "Xoa sach thanh cong!" << std::endl;
            addNotification("Sach da bi xoa: " + bookTitle);
            return true;
        }
    }

    std::cout << "Loi: Khong tim thay sach voi ID: " << bookId << std::endl;
    return false;
}

bool LibrarySystem::updateBookQuantity(int bookId, int newQuantity) {
    if (!isAdminLoggedIn()) {
        std::cout << "Loi: Chi quan tri vien moi duoc cap nhat so luong." << std::endl;
        return false;
    }

    Book* book = findBookById(bookId);
    if (book) {
        if (newQuantity < 0) {
            std::cout << "Loi: So luong khong hop le." << std::endl;
            return false;
        }

        book->setQuantity(newQuantity);
        std::cout << "Cap nhat so luong thanh cong!" << std::endl;
        addNotification("So luong sach ID " + std::to_string(bookId) +
            " da duoc cap nhat: " + std::to_string(newQuantity));
        return true;
    }

    std::cout << "Loi: Khong tim thay sach voi ID: " << bookId << std::endl;
    return false;
}

bool LibrarySystem::updateBookInfo(int bookId, const std::string& title,
    const std::string& author, const std::string& category,
    int publishYear) {
    if (!isAdminLoggedIn()) {
        std::cout << "Loi: Chi quan tri vien moi duoc chinh sua thong tin sach." << std::endl;
        return false;
    }

    Book* book = findBookById(bookId);
    if (book) {
        if (!validateBookData(title, author, category, publishYear, book->getQuantity())) {
            return false;
        }

        book->setTitle(title);
        book->setAuthor(author);
        book->setCategory(category);
        book->setPublishYear(publishYear);

        std::cout << "Cap nhat thong tin sach thanh cong!" << std::endl;
        addNotification("Thong tin sach ID " + std::to_string(bookId) + " da duoc cap nhat");
        return true;
    }

    std::cout << "Loi: Khong tim thay sach voi ID: " << bookId << std::endl;
    return false;
}

// ========== NOTIFICATION SYSTEM ==========
void LibrarySystem::addNotification(const std::string& message) {
    std::string timestamp = getCurrentDateTime();
    notifications.push_back("[" + timestamp + "] " + message);

    if (notifications.size() > MAX_NOTIFICATIONS) {
        notifications.erase(notifications.begin());
    }
}

std::vector<std::string> LibrarySystem::getNotifications() const {
    return notifications;
}

void LibrarySystem::clearNotifications() {
    notifications.clear();
}

// ========== GETTERS ==========
User* LibrarySystem::getCurrentUser() const {
    return currentUser;
}

Book* LibrarySystem::getBookById(int bookId) const {
    for (const Book& book : books) {
        if (book.getBookId() == bookId) {
            return const_cast<Book*>(&book);
        }
    }
    return nullptr;
}

Member* LibrarySystem::getMemberById(int memberId) const {
    for (User* user : users) {
        if (user->getId() == memberId && user->getRole() == "Member") {
            Member* member = dynamic_cast<Member*>(user);
            return member;
        }
    }
    return nullptr;
}

Loan* LibrarySystem::getLoanById(int loanId) {
    for (Loan& loan : loans) {
        if (loan.getLoanId() == loanId) {
            return &loan;
        }
    }
    return nullptr;
}

bool LibrarySystem::isAdminLoggedIn() const {
    return currentUser && currentUser->getRole() == "Admin";
}

bool LibrarySystem::isMemberLoggedIn() const {
    return currentUser && currentUser->getRole() == "Member";
}

// ========== HELPER METHODS ==========
Book* LibrarySystem::findBookById(int bookId) {
    for (Book& book : books) {
        if (book.getBookId() == bookId) {
            return &book;
        }
    }
    return nullptr;
}

Member* LibrarySystem::findMemberById(int memberId) const {
    for (User* user : users) {
        if (user->getId() == memberId && user->getRole() == "Member") {
            return dynamic_cast<Member*>(user);
        }
    }
    return nullptr;
}

User* LibrarySystem::findUserByEmail(const std::string& email) const {
    for (User* user : users) {
        if (user->getEmail() == email) {
            return user;
        }
    }
    return nullptr;
}

// ========== UTILITY METHODS ==========
std::string LibrarySystem::getCurrentDate() const {
    return ::getCurrentDate();
}

int LibrarySystem::getNextBookId() {
    return nextBookId++;
}

int LibrarySystem::getNextLoanId() {
    return nextLoanId++;
}

// ========== INITIALIZE ==========
void LibrarySystem::initializeSampleData() {
    // Thêm sách mẫu
    books.push_back(Book(nextBookId++, "Lap trinh C++ co ban", "Bjarne Stroustrup",
        "Lap trinh", 2013, 5));
    books.push_back(Book(nextBookId++, "Clean Code: Handbook of Agile Software Craftsmanship",
        "Robert C. Martin", "Lap trinh", 2008, 3));
    books.push_back(Book(nextBookId++, "Design Patterns: Elements of Reusable Object-Oriented Software",
        "Erich Gamma", "Cong nghe phan mem", 1994, 2));
    books.push_back(Book(nextBookId++, "The Pragmatic Programmer",
        "Andrew Hunt", "Lap trinh", 1999, 4));
    books.push_back(Book(nextBookId++, "Giao trinh Toan cao cap",
        "Nguyen Van A", "Toan hoc", 2020, 10));

    // Thêm admin mặc định
    Admin* admin = new Admin(0, "Quan Tri Vien", "admin@library.com",
        "admin123", "0123456789");
    users.push_back(admin);

    // Thêm thành viên mẫu
    Member* member1 = new Member(nextUserId++, "Nguyen Van A", "a@student.com",
        "password123", "0912345678", "SV001",
        "2000-01-01", "Nam", "Ha Noi");
    users.push_back(member1);

    Member* member2 = new Member(nextUserId++, "Tran Thi B", "b@student.com",
        "password456", "0987654321", "SV002",
        "2001-05-15", "Nu", "Ho Chi Minh");
    users.push_back(member2);

    std::cout << "Khoi tao du lieu mau thanh cong!" << std::endl;
    std::cout << "Tai khoan admin: admin@library.com / admin123" << std::endl;
    std::cout << "Tai khoan thanh vien: a@student.com / password123" << std::endl;
}

void LibrarySystem::checkOverdueBooks() {
    if (!currentUser || !isMemberLoggedIn()) {
        return;
    }

    Member* member = dynamic_cast<Member*>(currentUser);
    if (!member) return;

    std::vector<Loan> memberLoans = getMemberLoans(member->getId());

    bool hasOverdue = false;
    for (const Loan& loan : memberLoans) {
        if (loan.isOverdue() && loan.getStatus() == "Active") {
            if (!hasOverdue) {
                std::cout << "\n=== CANH BAO SACH QUA HAN ===" << std::endl;
                hasOverdue = true;
            }
            std::cout << "Sach ID " << loan.getBookId()
                << " da qua han " << loan.calculateOverdueDays()
                << " ngay" << std::endl;
        }
    }

    if (hasOverdue) {
        std::cout << "Vui long tra sach som de tranh phi phat." << std::endl;
        std::cout << "=================================" << std::endl;
    }
}

void LibrarySystem::sendNotifications() {
    if (!notifications.empty()) {
        std::cout << "\n=== THONG BAO MOI ===" << std::endl;
        for (const std::string& notification : notifications) {
            std::cout << notification << std::endl;
        }
        std::cout << "=====================" << std::endl;
    }
}

// ========== STATISTICS ==========
int LibrarySystem::getTotalBooks() const {
    return static_cast<int>(books.size());
}

int LibrarySystem::getTotalMembers() const {
    int count = 0;
    for (User* user : users) {
        if (user->getRole() == "Member") {
            count++;
        }
    }
    return count;
}

int LibrarySystem::getTotalLoans() const {
    return static_cast<int>(loans.size());
}

int LibrarySystem::getActiveLoans() const {
    int count = 0;
    for (const Loan& loan : loans) {
        if (loan.getStatus() == "Active") {
            count++;
        }
    }
    return count;
}

double LibrarySystem::getTotalLateFees() const {
    double total = 0.0;
    for (User* user : users) {
        if (user->getRole() == "Member") {
            Member* member = dynamic_cast<Member*>(user);
            if (member) {
                total += member->getTotalLateFee();
            }
        }
    }
    return total;
}

// ========== PRIVATE METHODS ==========
bool LibrarySystem::isEmailExists(const std::string& email) const {
    return findUserByEmail(email) != nullptr;
}

bool LibrarySystem::validateBookData(const std::string& title, const std::string& author,
    const std::string& category, int publishYear,
    int quantity) const {
    if (title.empty() || author.empty() || category.empty()) {
        std::cout << "Loi: Tieu de, tac gia va the loai khong duoc de trong." << std::endl;
        return false;
    }

    time_t now = time(0);
    tm localTime;
#ifdef _WIN32
    localtime_s(&localTime, &now);
#else
    localtime_r(&now, &localTime);
#endif
    int currentYear = localTime.tm_year + 1900;

    if (publishYear < 0 || publishYear > currentYear) {
        std::cout << "Loi: Nam xuat ban khong hop le. Phai tu 0 den " << currentYear << std::endl;
        return false;
    }

    if (quantity < 0) {
        std::cout << "Loi: So luong khong hop le." << std::endl;
        return false;
    }

    return true;
}