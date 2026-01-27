#include "LibrarySystem.h"
#include "Member.h"    
#include "Loan.h" 
#include "Book.h"
#include "config.h"
#include <iostream>
#include <string>
#include <limits>
#include <vector>

using namespace std;

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pressEnterToContinue() {
    cout << "\nNhan Enter de tiep tuc...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void displayMainMenu() {
    cout << "\n=== HE THONG QUAN LY THU VIEN ===" << endl;
    cout << "1. Dang ky thanh vien" << endl;
    cout << "2. Dang nhap" << endl;
    cout << "3. Tim kiem sach" << endl;
    cout << "4. Xem danh sach sach" << endl;
    cout << "0. Thoat" << endl;
    cout << "Chon: ";
}

void displayMemberMenu() {
    cout << "\n=== MENU THANH VIEN ===" << endl;
    cout << "1. Xem thong tin ca nhan" << endl;
    cout << "2. Cap nhat thong tin ca nhan" << endl;
    cout << "3. Tim kiem sach" << endl;
    cout << "4. Xem tat ca sach" << endl;
    cout << "5. Muon sach" << endl;
    cout << "6. Tra sach" << endl;
    cout << "7. Dat truoc sach" << endl;
    cout << "8. Huy dat truoc sach" << endl;
    cout << "9. Xem sach dang muon" << endl;
    cout << "10. Xem sach da dat truoc" << endl;
    cout << "11. Xem thong tin muon sach" << endl;
    cout << "12. Thanh toan phi phat" << endl;
    cout << "13. Quen mat khau" << endl;
    cout << "14. Doi mat khau" << endl;
    cout << "15. Xem thong bao" << endl;
    cout << "0. Dang xuat" << endl;
    cout << "Chon: ";
}

void displayAdminMenu() {
    cout << "\n=== MENU QUAN TRI VIEN ===" << endl;
    cout << "1. Them sach moi" << endl;
    cout << "2. Xoa sach" << endl;
    cout << "3. Cap nhat thong tin sach" << endl;
    cout << "4. Cap nhat so luong sach" << endl;
    cout << "5. Tim kiem sach" << endl;
    cout << "6. Xem danh sach sach" << endl;
    cout << "7. Xem yeu cau muon sach cho phe duyet" << endl;
    cout << "8. Xem yeu cau tra sach cho phe duyet" << endl;
    cout << "9. Duyet yeu cau muon sach" << endl;
    cout << "10. Tu choi yeu cau muon sach" << endl;
    cout << "11. Duyet yeu cau tra sach" << endl;
    cout << "12. Tu choi yeu cau tra sach" << endl;
    cout << "13. Xem sach qua han" << endl;
    cout << "14. Xem thong tin thanh vien" << endl;
    cout << "15. Xem thong ke" << endl;
    cout << "16. Xem thong bao" << endl;
    cout << "0. Dang xuat" << endl;
    cout << "Chon: ";
}

void handleMemberMenu(LibrarySystem& system) {
    int choice;

    do {
        clearScreen();
        cout << "\n=== CHAO MUNG THANH VIEN ===" << endl;
        displayMemberMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: {
            clearScreen();
            cout << "\n=== THONG TIN CA NHAN ===" << endl;
            if (system.getCurrentUser()) {
                system.getCurrentUser()->displayProfile();
            }
            pressEnterToContinue();
            break;
        }

        case 2: {
            clearScreen();
            cout << "\n=== CAP NHAT THONG TIN ===" << endl;
            string name, phone, address, gender, dob;
            cout << "Nhap ten moi (de trong neu giu nguyen): ";
            getline(cin, name);
            cout << "Nhap so dien thoai moi: ";
            getline(cin, phone);
            cout << "Nhap dia chi moi: ";
            getline(cin, address);
            cout << "Nhap gioi tinh moi: ";
            getline(cin, gender);
            cout << "Nhap ngay sinh moi (YYYY-MM-DD): ";
            getline(cin, dob);

            if (system.updateCurrentUserInfo(name, phone, address, gender, dob)) {
                cout << "Cap nhat thanh cong!" << endl;
            }
            pressEnterToContinue();
            break;
        }

        case 3: {
            clearScreen();
            string keyword;
            cout << "\n=== TIM KIEM SACH ===" << endl;
            cout << "Nhap tu khoa tim kiem: ";
            getline(cin, keyword);

            auto results = system.searchBooks(keyword);

            if (results.empty()) {
                cout << "Khong tim thay sach phu hop!" << endl;
            }
            else {
                cout << "\nTim thay " << results.size() << " ket qua:" << endl;
                for (size_t i = 0; i < results.size(); i++) {
                    cout << i + 1 << ". ";
                    results[i]->displayShortInfo();
                }
            }
            pressEnterToContinue();
            break;
        }

        case 4: {
            clearScreen();
            cout << "\n=== DANH SACH SACH ===" << endl;
            auto allBooks = system.getAllBooks();
            if (allBooks.empty()) {
                cout << "Thu vien chua co sach!" << endl;
            }
            else {
                cout << "Tong so sach: " << allBooks.size() << endl;
                for (size_t i = 0; i < allBooks.size(); i++) {
                    cout << "\n" << i + 1 << ". ";
                    allBooks[i]->displayShortInfo();
                }
            }
            pressEnterToContinue();
            break;
        }

        case 5: {
            clearScreen();
            cout << "\n=== MUON SACH ===" << endl;
            auto allBooks = system.getAllBooks();
            if (allBooks.empty()) {
                cout << "Thu vien chua co sach!" << endl;
            }
            else {
                cout << "Danh sach sach:" << endl;
                for (size_t i = 0; i < allBooks.size(); i++) {
                    cout << i + 1 << ". ";
                    allBooks[i]->displayShortInfo();
                }

                cout << "\nNhap ID sach muon muon: ";
                int bookId;
                cin >> bookId;

                if (system.requestBorrowBook(bookId)) {
                    cout << "Yeu cau muon sach da duoc gui!" << endl;
                }
            }
            pressEnterToContinue();
            break;
        }

        case 6: {
            clearScreen();
            cout << "\n=== TRA SACH ===" << endl;
            auto borrowedIds = system.getBorrowedBookIds();
            if (borrowedIds.empty()) {
                cout << "Ban khong muon sach nao!" << endl;
            }
            else {
                cout << "Danh sach sach dang muon:" << endl;
                for (size_t i = 0; i < borrowedIds.size(); i++) {
                    Book* book = system.getBookById(borrowedIds[i]);
                    if (book) {
                        cout << i + 1 << ". ID: " << borrowedIds[i]
                            << " - " << book->getTitle() << endl;
                    }
                }

                cout << "\nNhap ID sach muon tra: ";
                int bookId;
                cin >> bookId;

                if (system.requestReturnBook(bookId)) {
                    cout << "Yeu cau tra sach da duoc gui!" << endl;
                }
            }
            pressEnterToContinue();
            break;
        }

        case 7: {
            clearScreen();
            cout << "\n=== DAT TRUOC SACH ===" << endl;
            auto allBooks = system.getAllBooks();
            if (allBooks.empty()) {
                cout << "Thu vien chua co sach!" << endl;
            }
            else {
                cout << "Danh sach sach:" << endl;
                for (size_t i = 0; i < allBooks.size(); i++) {
                    cout << i + 1 << ". ";
                    allBooks[i]->displayShortInfo();
                }

                cout << "\nNhap ID sach muon dat truoc: ";
                int bookId;
                cin >> bookId;

                if (system.reserveBook(bookId)) {
                    cout << "Dat truoc sach thanh cong!" << endl;
                }
            }
            pressEnterToContinue();
            break;
        }

        case 8: {
            clearScreen();
            cout << "\n=== HUY DAT TRUOC SACH ===" << endl;
            auto reservedIds = system.getReservedBookIds();
            if (reservedIds.empty()) {
                cout << "Ban khong dat truoc sach nao!" << endl;
            }
            else {
                cout << "Danh sach sach da dat truoc:" << endl;
                for (size_t i = 0; i < reservedIds.size(); i++) {
                    Book* book = system.getBookById(reservedIds[i]);
                    if (book) {
                        cout << i + 1 << ". ID: " << reservedIds[i]
                            << " - " << book->getTitle() << endl;
                    }
                }

                cout << "\nNhap ID sach muon huy dat truoc: ";
                int bookId;
                cin >> bookId;

                if (system.cancelReservation(bookId)) {
                    cout << "Huy dat truoc thanh cong!" << endl;
                }
            }
            pressEnterToContinue();
            break;
        }

        case 9: {
            clearScreen();
            cout << "\n=== SACH DANG MUON ===" << endl;
            auto borrowedIds = system.getBorrowedBookIds();
            if (borrowedIds.empty()) {
                cout << "Ban khong muon sach nao!" << endl;
            }
            else {
                cout << "Ban dang muon " << borrowedIds.size() << " sach:" << endl;
                for (size_t i = 0; i < borrowedIds.size(); i++) {
                    Book* book = system.getBookById(borrowedIds[i]);
                    if (book) {
                        cout << "\n" << i + 1 << ". ";
                        book->displayInfo();
                    }
                }
            }
            pressEnterToContinue();
            break;
        }

        case 10: {
            clearScreen();
            cout << "\n=== SACH DA DAT TRUOC ===" << endl;
            auto reservedIds = system.getReservedBookIds();
            if (reservedIds.empty()) {
                cout << "Ban khong dat truoc sach nao!" << endl;
            }
            else {
                cout << "Ban da dat truoc " << reservedIds.size() << " sach:" << endl;
                for (size_t i = 0; i < reservedIds.size(); i++) {
                    Book* book = system.getBookById(reservedIds[i]);
                    if (book) {
                        cout << "\n" << i + 1 << ". ";
                        book->displayInfo();
                    }
                }
            }
            pressEnterToContinue();
            break;
        }

        case 11: {
            clearScreen();
            cout << "\n=== THONG TIN MUON SACH ===" << endl;
            if (system.getCurrentUser()) {
                auto memberLoans = system.getMemberLoans(system.getCurrentUser()->getId());
                if (memberLoans.empty()) {
                    cout << "Khong co thong tin muon sach!" << endl;
                }
                else {
                    cout << "Tong so lan muon: " << memberLoans.size() << endl;
                    for (const auto& loan : memberLoans) {
                        loan.displayInfo();
                    }
                }
            }
            pressEnterToContinue();
            break;
        }

        case 12: {
            clearScreen();
            cout << "\n=== THANH TOAN PHI PHAT ===" << endl;
            double amount;
            cout << "Nhap so tien thanh toan: ";
            cin >> amount;

            if (system.payLateFee(amount)) {
                cout << "Thanh toan thanh cong!" << endl;
            }
            pressEnterToContinue();
            break;
        }

        case 13: {
            clearScreen();
            cout << "\n=== QUEN MAT KHAU ===" << endl;
            string email;
            cout << "Nhap email cua ban: ";
            getline(cin, email);

            if (system.forgotPassword(email)) {
                cout << "Vui long kiem tra email de lay token!" << endl;
            }
            pressEnterToContinue();
            break;
        }

        case 14: {
            clearScreen();
            cout << "\n=== DOI MAT KHAU ===" << endl;
            string email, token, newPass;
            cout << "Nhap email: ";
            getline(cin, email);
            cout << "Nhap token: ";
            getline(cin, token);
            cout << "Nhap mat khau moi: ";
            getline(cin, newPass);

            if (system.resetPasswordWithToken(email, token, newPass)) {
                cout << "Doi mat khau thanh cong!" << endl;
            }
            pressEnterToContinue();
            break;
        }

        case 15: {
            clearScreen();
            cout << "\n=== THONG BAO ===" << endl;
            auto notifications = system.getNotifications();
            if (notifications.empty()) {
                cout << "Khong co thong bao moi!" << endl;
            }
            else {
                for (const auto& notif : notifications) {
                    cout << "- " << notif << endl;
                }
            }
            pressEnterToContinue();
            break;
        }

        case 0:
            system.logout();
            cout << "Da dang xuat!" << endl;
            pressEnterToContinue();
            break;

        default:
            cout << "Lua chon khong hop le!" << endl;
            pressEnterToContinue();
        }

    } while (choice != 0 && system.isMemberLoggedIn());
}

void handleAdminMenu(LibrarySystem& system) {
    int choice;

    do {
        clearScreen();
        cout << "\n=== CHAO MUNG QUAN TRI VIEN ===" << endl;
        displayAdminMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: {
            clearScreen();
            cout << "\n=== THEM SACH MOI ===" << endl;
            string title, author, category;
            int publishYear, quantity;

            cout << "Nhap ten sach: ";
            getline(cin, title);
            cout << "Nhap tac gia: ";
            getline(cin, author);
            cout << "Nhap the loai: ";
            getline(cin, category);
            cout << "Nhap nam xuat ban: ";
            cin >> publishYear;
            cout << "Nhap so luong: ";
            cin >> quantity;

            if (system.addBook(title, author, category, publishYear, quantity)) {
                cout << "Them sach thanh cong!" << endl;
            }
            pressEnterToContinue();
            break;
        }

        case 2: {
            clearScreen();
            cout << "\n=== XOA SACH ===" << endl;
            auto allBooks = system.getAllBooks();
            if (allBooks.empty()) {
                cout << "Thu vien chua co sach!" << endl;
            }
            else {
                cout << "Danh sach sach:" << endl;
                for (size_t i = 0; i < allBooks.size(); i++) {
                    cout << i + 1 << ". ";
                    allBooks[i]->displayShortInfo();
                }

                cout << "\nNhap ID sach muon xoa: ";
                int bookId;
                cin >> bookId;

                if (system.deleteBook(bookId)) {
                    cout << "Xoa sach thanh cong!" << endl;
                }
            }
            pressEnterToContinue();
            break;
        }

        case 3: {
            clearScreen();
            cout << "\n=== CAP NHAT THONG TIN SACH ===" << endl;
            auto allBooks = system.getAllBooks();
            if (allBooks.empty()) {
                cout << "Thu vien chua co sach!" << endl;
            }
            else {
                cout << "Danh sach sach:" << endl;
                for (size_t i = 0; i < allBooks.size(); i++) {
                    cout << i + 1 << ". ";
                    allBooks[i]->displayShortInfo();
                }

                cout << "\nNhap ID sach muon cap nhat: ";
                int bookId;
                cin >> bookId;
                cin.ignore();

                string title, author, category;
                int publishYear;

                cout << "Nhap ten sach moi: ";
                getline(cin, title);
                cout << "Nhap tac gia moi: ";
                getline(cin, author);
                cout << "Nhap the loai moi: ";
                getline(cin, category);
                cout << "Nhap nam xuat ban moi: ";
                cin >> publishYear;

                if (system.updateBookInfo(bookId, title, author, category, publishYear)) {
                    cout << "Cap nhat thanh cong!" << endl;
                }
            }
            pressEnterToContinue();
            break;
        }

        case 4: {
            clearScreen();
            cout << "\n=== CAP NHAT SO LUONG SACH ===" << endl;
            auto allBooks = system.getAllBooks();
            if (allBooks.empty()) {
                cout << "Thu vien chua co sach!" << endl;
            }
            else {
                cout << "Danh sach sach:" << endl;
                for (size_t i = 0; i < allBooks.size(); i++) {
                    cout << i + 1 << ". ";
                    allBooks[i]->displayShortInfo();
                }

                cout << "\nNhap ID sach muon cap nhat: ";
                int bookId, newQuantity;
                cin >> bookId;
                cout << "Nhap so luong moi: ";
                cin >> newQuantity;

                if (system.updateBookQuantity(bookId, newQuantity)) {
                    cout << "Cap nhat thanh cong!" << endl;
                }
            }
            pressEnterToContinue();
            break;
        }

        case 5: {
            clearScreen();
            string keyword;
            cout << "\n=== TIM KIEM SACH ===" << endl;
            cout << "Nhap tu khoa tim kiem: ";
            getline(cin, keyword);

            auto results = system.searchBooks(keyword);

            if (results.empty()) {
                cout << "Khong tim thay sach phu hop!" << endl;
            }
            else {
                cout << "\nTim thay " << results.size() << " ket qua:" << endl;
                for (size_t i = 0; i < results.size(); i++) {
                    cout << i + 1 << ". ";
                    results[i]->displayInfo();
                }
            }
            pressEnterToContinue();
            break;
        }

        case 6: {
            clearScreen();
            cout << "\n=== DANH SACH SACH ===" << endl;
            auto allBooks = system.getAllBooks();
            if (allBooks.empty()) {
                cout << "Thu vien chua co sach!" << endl;
            }
            else {
                cout << "Tong so sach: " << allBooks.size() << endl;
                for (size_t i = 0; i < allBooks.size(); i++) {
                    cout << "\n" << i + 1 << ". ";
                    allBooks[i]->displayInfo();
                }
            }
            pressEnterToContinue();
            break;
        }

        case 7: {
            clearScreen();
            cout << "\n=== YEU CAU MUON SACH CHO PHE DUYET ===" << endl;
            auto pendingLoans = system.getPendingLoans();
            int borrowCount = 0;

            for (const auto& loan : pendingLoans) {
                if (loan.getRequestType() == "BORROW") {
                    borrowCount++;
                    loan.displayInfo();
                }
            }

            if (borrowCount == 0) {
                cout << "Khong co yeu cau muon sach cho phe duyet!" << endl;
            }
            else {
                cout << "Tong so: " << borrowCount << " yeu cau" << endl;
            }
            pressEnterToContinue();
            break;
        }

        case 8: {
            clearScreen();
            cout << "\n=== YEU CAU TRA SACH CHO PHE DUYET ===" << endl;
            auto pendingLoans = system.getPendingLoans();
            int returnCount = 0;

            for (const auto& loan : pendingLoans) {
                if (loan.getRequestType() == "RETURN") {
                    returnCount++;
                    loan.displayInfo();
                }
            }

            if (returnCount == 0) {
                cout << "Khong co yeu cau tra sach cho phe duyet!" << endl;
            }
            else {
                cout << "Tong so: " << returnCount << " yeu cau" << endl;
            }
            pressEnterToContinue();
            break;
        }

        case 9: {
            clearScreen();
            cout << "\n=== DUYET YEU CAU MUON SACH ===" << endl;
            auto pendingLoans = system.getPendingLoans();
            vector<int> borrowLoanIds;

            for (const auto& loan : pendingLoans) {
                if (loan.getRequestType() == "BORROW") {
                    borrowLoanIds.push_back(loan.getLoanId());
                    loan.displayInfo();
                }
            }

            if (borrowLoanIds.empty()) {
                cout << "Khong co yeu cau muon sach cho phe duyet!" << endl;
            }
            else {
                int loanId;
                cout << "\nNhap ID yeu cau muon sach muon duyet: ";
                cin >> loanId;

                if (system.approveBorrowRequest(loanId)) {
                    cout << "Da duyet yeu cau!" << endl;
                }
            }
            pressEnterToContinue();
            break;
        }

        case 10: {
            clearScreen();
            cout << "\n=== TU CHOI YEU CAU MUON SACH ===" << endl;
            auto pendingLoans = system.getPendingLoans();
            vector<int> borrowLoanIds;

            for (const auto& loan : pendingLoans) {
                if (loan.getRequestType() == "BORROW") {
                    borrowLoanIds.push_back(loan.getLoanId());
                    loan.displayInfo();
                }
            }

            if (borrowLoanIds.empty()) {
                cout << "Khong co yeu cau muon sach cho phe duyet!" << endl;
            }
            else {
                int loanId;
                cout << "\nNhap ID yeu cau muon sach muon tu choi: ";
                cin >> loanId;

                if (system.rejectBorrowRequest(loanId)) {
                    cout << "Da tu choi yeu cau!" << endl;
                }
            }
            pressEnterToContinue();
            break;
        }

        case 11: {
            clearScreen();
            cout << "\n=== DUYET YEU CAU TRA SACH ===" << endl;
            auto pendingLoans = system.getPendingLoans();
            vector<int> returnLoanIds;

            for (const auto& loan : pendingLoans) {
                if (loan.getRequestType() == "RETURN") {
                    returnLoanIds.push_back(loan.getLoanId());
                    loan.displayInfo();
                }
            }

            if (returnLoanIds.empty()) {
                cout << "Khong co yeu cau tra sach cho phe duyet!" << endl;
            }
            else {
                int loanId;
                cout << "\nNhap ID yeu cau tra sach muon duyet: ";
                cin >> loanId;

                if (system.approveReturnRequest(loanId)) {
                    cout << "Da duyet yeu cau!" << endl;
                }
            }
            pressEnterToContinue();
            break;
        }

        case 12: {
            clearScreen();
            cout << "\n=== TU CHOI YEU CAU TRA SACH ===" << endl;
            auto pendingLoans = system.getPendingLoans();
            vector<int> returnLoanIds;

            for (const auto& loan : pendingLoans) {
                if (loan.getRequestType() == "RETURN") {
                    returnLoanIds.push_back(loan.getLoanId());
                    loan.displayInfo();
                }
            }

            if (returnLoanIds.empty()) {
                cout << "Khong co yeu cau tra sach cho phe duyet!" << endl;
            }
            else {
                int loanId;
                cout << "\nNhap ID yeu cau tra sach muon tu choi: ";
                cin >> loanId;

                if (system.rejectReturnRequest(loanId)) {
                    cout << "Da tu choi yeu cau!" << endl;
                }
            }
            pressEnterToContinue();
            break;
        }

        case 13: {
            clearScreen();
            cout << "\n=== SACH QUA HAN ===" << endl;
            auto overdueLoans = system.getOverdueLoans();

            if (overdueLoans.empty()) {
                cout << "Khong co sach nao qua han!" << endl;
            }
            else {
                cout << "Tong so sach qua han: " << overdueLoans.size() << endl;
                for (const auto& loan : overdueLoans) {
                    loan.displayInfo();
                }
            }
            pressEnterToContinue();
            break;
        }

        case 14: {
            clearScreen();
            cout << "\n=== THONG TIN THANH VIEN ===" << endl;
            // Lấy danh sách thành viên
            // Trong hệ thống hiện tại chưa có phương thức lấy tất cả thành viên
            // Cần thêm phương thức này vào LibrarySystem
            cout << "Chuc nang dang phat trien..." << endl;
            pressEnterToContinue();
            break;
        }

        case 15: {
            clearScreen();
            cout << "\n=== THONG KE ===" << endl;
            cout << "Tong so sach: " << system.getTotalBooks() << endl;
            cout << "Tong so thanh vien: " << system.getTotalMembers() << endl;
            cout << "Tong so phieu muon: " << system.getTotalLoans() << endl;
            cout << "So phieu muon dang hoat dong: " << system.getActiveLoans() << endl;
            cout << "Tong phi phat: " << system.getTotalLateFees() << " VND" << endl;
            pressEnterToContinue();
            break;
        }

        case 16: {
            clearScreen();
            cout << "\n=== THONG BAO ===" << endl;
            auto notifications = system.getNotifications();
            if (notifications.empty()) {
                cout << "Khong co thong bao moi!" << endl;
            }
            else {
                for (const auto& notif : notifications) {
                    cout << "- " << notif << endl;
                }
            }
            pressEnterToContinue();
            break;
        }

        case 0:
            system.logout();
            cout << "Da dang xuat!" << endl;
            pressEnterToContinue();
            break;

        default:
            cout << "Lua chon khong hop le!" << endl;
            pressEnterToContinue();
        }

    } while (choice != 0 && system.isAdminLoggedIn());
}

int main() {
    LibrarySystem system;
    int choice;

    clearScreen();
    cout << "==========================================" << endl;
    cout << "   HE THONG QUAN LY THU VIEN DIEN TU" << endl;
    cout << "==========================================" << endl;
    cout << "Tai khoan admin mau: admin@library.com / admin123" << endl;
    cout << "Tai khoan thanh vien mau: a@student.com / password123" << endl;

    do {
        displayMainMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: {
            clearScreen();
            string name, email, pass, phone, mssv, dob, gender, address;
            cout << "\n=== DANG KY THANH VIEN ===" << endl;
            cout << "Ho ten: "; getline(cin, name);
            cout << "Email: "; getline(cin, email);
            cout << "Mat khau: "; getline(cin, pass);
            cout << "So dien thoai: "; getline(cin, phone);
            cout << "Ma so sinh vien: "; getline(cin, mssv);
            cout << "Ngay sinh (YYYY-MM-DD): "; getline(cin, dob);
            cout << "Gioi tinh: "; getline(cin, gender);
            cout << "Dia chi: "; getline(cin, address);

            system.registerMember(name, email, pass, phone, mssv, dob, gender, address);
            pressEnterToContinue();
            clearScreen();
            break;
        }

        case 2: {
            clearScreen();
            string email, pass;
            cout << "\n=== DANG NHAP ===" << endl;
            cout << "Email: "; getline(cin, email);
            cout << "Mat khau: "; getline(cin, pass);

            if (system.login(email, pass)) {
                cout << "\nDang nhap thanh cong!" << endl;
                system.sendNotifications();

                // Hiển thị menu chức năng tương ứng
                if (system.isMemberLoggedIn()) {
                    handleMemberMenu(system);
                }
                else if (system.isAdminLoggedIn()) {
                    handleAdminMenu(system);
                }
            }
            else {
                pressEnterToContinue();
                clearScreen();
            }
            break;
        }

        case 3: {
            clearScreen();
            string keyword;
            cout << "\n=== TIM KIEM SACH ===" << endl;
            cout << "Nhap tu khoa tim kiem: ";
            getline(cin, keyword);

            auto results = system.searchBooks(keyword);

            if (results.empty()) {
                cout << "Khong tim thay sach phu hop!" << endl;
            }
            else {
                cout << "\nTim thay " << results.size() << " ket qua:" << endl;
                for (size_t i = 0; i < results.size(); i++) {
                    cout << i + 1 << ". ";
                    results[i]->displayShortInfo();
                }
            }
            pressEnterToContinue();
            clearScreen();
            break;
        }

        case 4: {
            clearScreen();
            cout << "\n=== DANH SACH SACH ===" << endl;
            auto allBooks = system.getAllBooks();
            if (allBooks.empty()) {
                cout << "Thu vien chua co sach!" << endl;
            }
            else {
                cout << "Tong so sach: " << allBooks.size() << endl;
                for (size_t i = 0; i < allBooks.size(); i++) {
                    cout << "\n" << i + 1 << ". ";
                    allBooks[i]->displayShortInfo();
                }
            }
            pressEnterToContinue();
            clearScreen();
            break;
        }

        case 0:
            clearScreen();
            cout << "\nCam on ban da su dung he thong!" << endl;
            cout << "Hen gap lai!" << endl;
            break;

        default:
            cout << "Lua chon khong hop le!" << endl;
            pressEnterToContinue();
            clearScreen();
        }

    } while (choice != 0);

    return 0;
}