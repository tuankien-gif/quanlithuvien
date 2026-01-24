#include "../include/Member.h"
#include <iostream>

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
    // Generate memberCode based on mssv or id
    this->memberCode = "MEM-" + std::to_string(id);
}

bool Member::borrowBook() {
    std::cout << "Member " << this->fullName << " is requesting to borrow a book." << std::endl;
    // Logic for borrowing will be implemented in LibraryController
    return true;
}

bool Member::returnBook() {
    std::cout << "Member " << this->fullName << " is requesting to return a book." << std::endl;
    // Logic for returning will be implemented in LibraryController
    return true;
}

bool Member::reserveBook() {
    std::cout << "Member " << this->fullName << " is reserving a book." << std::endl;
    // Logic for reservation will be implemented in LibraryController
    return true;
}

// Getters
std::string Member::getMssv() const { return mssv; }
std::string Member::getDob() const { return dateOfBirth; }
std::string Member::getGender() const { return gender; }
std::string Member::getAddress() const { return address; }
std::string Member::getMemberCode() const { return memberCode; }

// Setters
void Member::setAddress(const std::string& newAddress) {
    this->address = newAddress;
}

void Member::setMssv(const std::string& newMssv) {
    this->mssv = newMssv;
}

// Extended profile update - allows updating all Member-specific fields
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
