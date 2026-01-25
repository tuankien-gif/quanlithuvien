#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"
#include "Book.h"

class Admin : public User {
public:
    Admin();
    Admin(int id, std::string fullName, std::string email,
        std::string password, std::string phone);

    bool addBook(Book* book);
    bool removeBook(int bookId);

    void displayProfile() const;
};

#endif // ADMIN_H