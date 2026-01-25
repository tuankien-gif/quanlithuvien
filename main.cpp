#include <iostream>
#include <string>
#include "LibrarySystem.h"

using namespace std;

void displayMainMenu();
void displayMemberMenu();
void displayAdminMenu();
void handleMemberRegistration(LibrarySystem& lib);
void handleMemberLogin(LibrarySystem& lib);
void handleAdminLogin(LibrarySystem& lib);
void handleBookSearch(LibrarySystem& lib);
void handleBorrowBook(LibrarySystem& lib);
void handleReturnBook(LibrarySystem& lib);
void handleViewProfile(LibrarySystem& lib);
void handleUpdateProfile(LibrarySystem& lib);

int main() {
    LibrarySystem library;
    int choice;

    cout << "=== HE THONG QUAN LY THU VIEN ===" << endl;

    do {
        displayMainMenu();
        cout << "Nhap lua chon: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: handleMemberRegistration(library); break;
        case 2: handleMemberLogin(library); break;
        case 3: handleAdminLogin(library); break;
        case 4: handleBookSearch(library); break;
        case 5: {
            string email;
            cout << "Nhap email: ";
            getline(cin, email);
            library.forgotPassword(email);
            break;
        }
        case 0: cout << "Tam biet!\n"; break;
        default: cout << "Lua chon khong hop le!\n";
        }

        if (choice != 0 && library.getCurrentUser() != nullptr) {
            if (library.isMemberLoggedIn()) {
                int memberChoice;
                do {
                    displayMemberMenu();
                    cout << "Nhap lua chon: ";
                    cin >> memberChoice;
                    cin.ignore();

                    switch (memberChoice) {
                    case 1: handleBookSearch(library); break;
                    case 2: handleBorrowBook(library); break;
                    case 3: handleReturnBook(library); break;
                    case 4: handleViewProfile(library); break;
                    case 5: handleUpdateProfile(library); break;
                    case 6: library.logout(); break;
                    case 0: break;
                    default: cout << "Lua chon khong hop le!\n";
                    }
                } while (memberChoice != 0 && memberChoice != 6);
            }
            else if (library.isAdminLoggedIn()) {
                int adminChoice;
                do {
                    displayAdminMenu();
                    cout << "Nhap lua chon: ";
                    cin >> adminChoice;
                    cin.ignore();

                    switch (adminChoice) {
                    case 1: handleBookSearch(library); break;
                    case 2: handleViewProfile(library); break;
                    case 3: library.logout(); break;
                    case 0: break;
                    default: cout << "Lua chon khong hop le!\n";
                    }
                } while (adminChoice != 0 && adminChoice != 3);
            }
        }

    } while (choice != 0);

    return 0;
}

void displayMainMenu() {
    cout << "\n=== MENU CHINH ===" << endl;
    cout << "1. Dang ky thanh vien" << endl;
    cout << "2. Dang nhap thanh vien" << endl;
    cout << "3. Dang nhap quan tri" << endl;
    cout << "4. Tim kiem sach" << endl;
    cout << "5. Quen mat khau" << endl;
    cout << "0. Thoat" << endl;
    cout << "==================" << endl;
}

void displayMemberMenu() {
    cout << "\n=== MENU THANH VIEN ===" << endl;
    cout << "1. Tim kiem sach" << endl;
    cout << "2. Muon sach" << endl;
    cout << "3. Tra sach" << endl;
    cout << "4. Xem thong tin ca nhan" << endl;
    cout << "5. Cap nhat thong tin" << endl;
    cout << "6. Dang xuat" << endl;
    cout << "0. Quay lai" << endl;
    cout << "=======================" << endl;
}

void displayAdminMenu() {
    cout << "\n=== MENU QUAN TRI ===" << endl;
    cout << "1. Tim kiem sach" << endl;
    cout << "2. Xem thong tin" << endl;
    cout << "3. Dang xuat" << endl;
    cout << "0. Quay lai" << endl;
    cout << "=====================" << endl;
}

void handleMemberRegistration(LibrarySystem& lib) {
    cout << "\n=== DANG KY THANH VIEN ===" << endl;

    string fullName, email, password, phone, mssv, dob, gender, address;

    cout << "Ho ten: ";
    getline(cin, fullName);

    cout << "Email: ";
    getline(cin, email);

    cout << "Mat khau: ";
    getline(cin, password);

    cout << "So dien thoai: ";
    getline(cin, phone);

    cout << "Ma so sinh vien: ";
    getline(cin, mssv);

    cout << "Ngay sinh (YYYY-MM-DD): ";
    getline(cin, dob);

    cout << "Gioi tinh: ";
    getline(cin, gender);

    cout << "Dia chi: ";
    getline(cin, address);

    if (lib.registerMember(fullName, email, password, phone, mssv, dob, gender, address)) {
        cout << "Dang ky thanh cong!\n";
    }
    else {
        cout << "Dang ky that bai!\n";
    }
}

void handleMemberLogin(LibrarySystem& lib) {
    cout << "\n=== DANG NHAP THANH VIEN ===" << endl;

    string email, password;

    cout << "Email: ";
    getline(cin, email);

    cout << "Mat khau: ";
    getline(cin, password);

    if (lib.login(email, password)) {
        cout << "Dang nhap thanh cong!\n";
    }
    else {
        cout << "Dang nhap that bai!\n";
    }
}

void handleAdminLogin(LibrarySystem& lib) {
    cout << "\n=== DANG NHAP QUAN TRI ===" << endl;

    string email = "admin@library.com";
    string password = "admin123";

    string inputEmail, inputPassword;

    cout << "Email: ";
    getline(cin, inputEmail);

    cout << "Mat khau: ";
    getline(cin, inputPassword);

    if (lib.login(inputEmail, inputPassword)) {
        cout << "Dang nhap admin thanh cong!\n";
    }
    else {
        cout << "Dang nhap that bai!\n";
    }
}

void handleBookSearch(LibrarySystem& lib) {
    cout << "\n=== TIM KIEM SACH ===" << endl;

    string keyword;
    cout << "Nhap tu khoa: ";
    getline(cin, keyword);

    auto results = lib.searchBooks(keyword);

    if (results.empty()) {
        cout << "Khong tim thay sach!\n";
    }
    else {
        cout << "Tim thay " << results.size() << " ket qua:\n";
        for (auto book : results) {
            book->displayInfo();
        }
    }
}

void handleBorrowBook(LibrarySystem& lib) {
    cout << "\n=== MUON SACH ===" << endl;

    int bookId;
    cout << "Nhap ID sach: ";
    cin >> bookId;
    cin.ignore();

    if (lib.borrowBook(bookId)) {
        cout << "Muon sach thanh cong!\n";
    }
    else {
        cout << "Muon sach that bai!\n";
    }
}

void handleReturnBook(LibrarySystem& lib) {
    cout << "\n=== TRA SACH ===" << endl;

    int bookId;
    cout << "Nhap ID sach: ";
    cin >> bookId;
    cin.ignore();

    if (lib.returnBook(bookId)) {
        cout << "Tra sach thanh cong!\n";
    }
    else {
        cout << "Tra sach that bai!\n";
    }
}

void handleViewProfile(LibrarySystem& lib) {
    if (lib.getCurrentUser()) {
        lib.getCurrentUser()->displayProfile();
    }
    else {
        cout << "Chua dang nhap!\n";
    }
}

void handleUpdateProfile(LibrarySystem& lib) {
    cout << "\n=== CAP NHAT THONG TIN ===" << endl;

    string newName, newPhone, newAddress, newGender, newDob;

    cout << "Ho ten moi (de trong neu khong doi): ";
    getline(cin, newName);

    cout << "So dien thoai moi (de trong neu khong doi): ";
    getline(cin, newPhone);

    cout << "Dia chi moi (de trong neu khong doi): ";
    getline(cin, newAddress);

    cout << "Gioi tinh moi (de trong neu khong doi): ";
    getline(cin, newGender);

    cout << "Ngay sinh moi (de trong neu khong doi): ";
    getline(cin, newDob);

    if (lib.updateCurrentUserInfo(newName, newPhone, newAddress, newGender, newDob)) {
        cout << "Cap nhat thanh cong!\n";
    }
    else {
        cout << "Cap nhat that bai!\n";
    }
}