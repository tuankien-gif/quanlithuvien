#ifndef LIBRARY_SYSTEM_H
#define LIBRARY_SYSTEM_H

#include <vector>
#include <string>
#include "User.h"
#include "Member.h"
#include "Admin.h"
#include "Book.h"

class LibrarySystem {
private:
    std::vector<User*> users;
    std::vector<Book> books;
    User* currentUser;
    int nextUserId;
    int nextBookId;

public:
    LibrarySystem();
    ~LibrarySystem();

    bool registerMember(const std::string& fullName, const std::string& email,
        const std::string& password, const std::string& phone,
        const std::string& mssv, const std::string& dob,
        const std::string& gender, const std::string& address);

    bool login(const std::string& email, const std::string& password);

    bool forgotPassword(const std::string& email);

    bool updateCurrentUserInfo(const std::string& newName, const std::string& newPhone,
        const std::string& newAddress, const std::string& newGender,
        const std::string& newDob);

    std::vector<Book*> searchBooks(const std::string& keyword);

    bool borrowBook(int bookId);

    bool returnBook(int bookId);

    bool reserveBook(int bookId);

    User* getCurrentUser() const;
    bool isAdminLoggedIn() const;
    bool isMemberLoggedIn() const;
    void logout();
    void initializeSampleData();

private:
    User* findUserByEmail(const std::string& email);
    Book* findBookById(int bookId);
    bool isEmailExists(const std::string& email);
};

#endif // LIBRARY_SYSTEM_H