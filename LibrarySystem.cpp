#include "LibrarySystem.h"
#include <iostream>
#include <algorithm>
#include <cctype>

LibrarySystem::LibrarySystem() : currentUser(nullptr), nextUserId(1), nextBookId(1) {
    initializeSampleData();
}

LibrarySystem::~LibrarySystem() {
    for (User* user : users) {
        delete user;
    }
}

bool LibrarySystem::registerMember(const std::string& fullName, const std::string& email,
    const std::string& password, const std::string& phone,
    const std::string& mssv, const std::string& dob,
    const std::string& gender, const std::string& address) {

    if (isEmailExists(email)) {
        std::cout << "Error: Email already exists. Please use another email." << std::endl;
        return false;
    }

    if (fullName.empty() || email.empty() || password.empty()) {
        std::cout << "Error: All mandatory fields must be filled." << std::endl;
        return false;
    }

    if (email.find('@') == std::string::npos) {
        std::cout << "Error: Invalid email format." << std::endl;
        return false;
    }

    Member* newMember = new Member(nextUserId++, fullName, email, password, phone,
        mssv, dob, gender, address);
    users.push_back(newMember);
    std::cout << "Registration successful! Welcome, " << fullName << "!" << std::endl;
    return true;
}

bool LibrarySystem::login(const std::string& email, const std::string& password) {
    for (User* user : users) {
        if (user->getEmail() == email) {
            if (user->login(email, password)) {
                currentUser = user;
                return true;
            }
            return false;
        }
    }

    // Check for admin login
    if (email == "admin@library.com" && password == "admin123") {
        Admin* admin = new Admin(0, "System Admin", email, password, "0000000000");
        currentUser = admin;
        users.push_back(admin);
        std::cout << "Admin login successful!" << std::endl;
        return true;
    }

    std::cout << "Error: User not found." << std::endl;
    return false;
}

bool LibrarySystem::forgotPassword(const std::string& email) {
    User* user = findUserByEmail(email);
    if (user) {
        return user->resetPassword(email);
    }
    std::cout << "Error: Email not found in system." << std::endl;
    return false;
}

bool LibrarySystem::updateCurrentUserInfo(const std::string& newName, const std::string& newPhone,
    const std::string& newAddress, const std::string& newGender,
    const std::string& newDob) {
    if (!currentUser) {
        std::cout << "Error: No user logged in." << std::endl;
        return false;
    }

    if (isMemberLoggedIn()) {
        Member* member = dynamic_cast<Member*>(currentUser);
        if (member) {
            member->updateFullProfile(newName, newPhone, newAddress, newGender, newDob);
            return true;
        }
    }
    else {
        currentUser->updateProfile(newName, newPhone);
        return true;
    }
    return false;
}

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

bool LibrarySystem::borrowBook(int bookId) {
    if (!currentUser) {
        std::cout << "Error: Please login first." << std::endl;
        return false;
    }

    if (!isMemberLoggedIn()) {
        std::cout << "Error: Only members can borrow books." << std::endl;
        return false;
    }

    Book* book = findBookById(bookId);
    if (!book) {
        std::cout << "Error: Book not found." << std::endl;
        return false;
    }

    Member* member = dynamic_cast<Member*>(currentUser);
    return member->borrowBook(*book);
}

bool LibrarySystem::returnBook(int bookId) {
    if (!currentUser) {
        std::cout << "Error: Please login first." << std::endl;
        return false;
    }

    if (!isMemberLoggedIn()) {
        std::cout << "Error: Only members can return books." << std::endl;
        return false;
    }

    Book* book = findBookById(bookId);
    if (!book) {
        std::cout << "Error: Book not found." << std::endl;
        return false;
    }

    Member* member = dynamic_cast<Member*>(currentUser);
    return member->returnBook(*book);
}

bool LibrarySystem::reserveBook(int bookId) {
    if (!currentUser) {
        std::cout << "Error: Please login first." << std::endl;
        return false;
    }

    if (!isMemberLoggedIn()) {
        std::cout << "Error: Only members can reserve books." << std::endl;
        return false;
    }

    Book* book = findBookById(bookId);
    if (!book) {
        std::cout << "Error: Book not found." << std::endl;
        return false;
    }

    Member* member = dynamic_cast<Member*>(currentUser);
    return member->reserveBook(*book);
}

User* LibrarySystem::getCurrentUser() const {
    return currentUser;
}

bool LibrarySystem::isAdminLoggedIn() const {
    return currentUser && currentUser->getRole() == "Admin";
}

bool LibrarySystem::isMemberLoggedIn() const {
    return currentUser && currentUser->getRole() == "Member";
}

void LibrarySystem::logout() {
    if (currentUser) {
        currentUser->logout();
        currentUser = nullptr;
    }
}

void LibrarySystem::initializeSampleData() {
    books.push_back(Book(nextBookId++, "C++ Programming", "Bjarne Stroustrup", "Programming", 2013, 5));
    books.push_back(Book(nextBookId++, "Clean Code", "Robert C. Martin", "Programming", 2008, 3));
    books.push_back(Book(nextBookId++, "Design Patterns", "Erich Gamma", "Software Engineering", 1994, 2));
    books.push_back(Book(nextBookId++, "The Pragmatic Programmer", "Andrew Hunt", "Programming", 1999, 4));
    books.push_back(Book(nextBookId++, "Introduction to Algorithms", "Thomas H. Cormen", "Computer Science", 2009, 6));
}

User* LibrarySystem::findUserByEmail(const std::string& email) {
    for (User* user : users) {
        if (user->getEmail() == email) {
            return user;
        }
    }
    return nullptr;
}

Book* LibrarySystem::findBookById(int bookId) {
    for (Book& book : books) {
        if (book.getBookId() == bookId) {
            return &book;
        }
    }
    return nullptr;
}

bool LibrarySystem::isEmailExists(const std::string& email) {
    return findUserByEmail(email) != nullptr;
}