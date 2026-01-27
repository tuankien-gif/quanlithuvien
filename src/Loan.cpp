#include "Loan.h"
#include "config.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <ctime>

// Helper function to add days to a date
std::string addDaysToDate(const std::string& dateStr, int days) {
    int year, month, day;
    char dash1, dash2;
    std::stringstream ss(dateStr);
    if (ss >> year >> dash1 >> month >> dash2 >> day) {
        // Simple date calculation (not accurate for all cases but works for demo)
        day += days;
        while (day > 30) {
            day -= 30;
            month++;
        }
        while (month > 12) {
            month -= 12;
            year++;
        }

        std::stringstream result;
        result << year << "-"
            << std::setw(2) << std::setfill('0') << month << "-"
            << std::setw(2) << std::setfill('0') << day;
        return result.str();
    }
    return dateStr;
}

// Helper function to compare dates
bool isDateGreater(const std::string& date1, const std::string& date2) {
    return date1 > date2;
}

Loan::Loan() : loanId(0), memberId(0), bookId(0),
status("Pending"), requestType("BORROW"),
approvalStatus("PENDING"), lateFee(0.0) {
    borrowDate = getCurrentDate();
    dueDate = addDaysToDate(borrowDate, MAX_BORROW_DAYS);
}

Loan::Loan(int id, int memberId, int bookId,
    const std::string& borrowDate,
    const std::string& dueDate)
    : loanId(id), memberId(memberId), bookId(bookId),
    borrowDate(borrowDate.empty() ? getCurrentDate() : borrowDate),
    dueDate(dueDate.empty() ? addDaysToDate(this->borrowDate, MAX_BORROW_DAYS) : dueDate),
    status("Pending"), requestType("BORROW"),
    approvalStatus("PENDING"), lateFee(0.0) {
}

// Getters
int Loan::getLoanId() const { return loanId; }
int Loan::getMemberId() const { return memberId; }
int Loan::getBookId() const { return bookId; }
std::string Loan::getBorrowDate() const { return borrowDate; }
std::string Loan::getDueDate() const { return dueDate; }
std::string Loan::getReturnDate() const { return returnDate; }
std::string Loan::getStatus() const { return status; }
std::string Loan::getRequestType() const { return requestType; }
std::string Loan::getApprovalStatus() const { return approvalStatus; }
double Loan::getLateFee() const { return lateFee; }

// Setters
void Loan::setReturnDate(const std::string& date) {
    returnDate = date;
}

void Loan::setStatus(const std::string& newStatus) {
    status = newStatus;
}

void Loan::setRequestType(const std::string& type) {
    requestType = type;
}

void Loan::setApprovalStatus(const std::string& status) {
    approvalStatus = status;
}

void Loan::setLateFee(double fee) {
    lateFee = fee;
}

bool Loan::isOverdue() const {
    if (!returnDate.empty()) {
        return isDateGreater(returnDate, dueDate);
    }

    std::string currentDate = getCurrentDate();
    return isDateGreater(currentDate, dueDate);
}

int Loan::calculateOverdueDays() const {
    if (!isOverdue()) return 0;

    std::string endDate = returnDate.empty() ? getCurrentDate() : returnDate;

    // Simple day calculation (assumes 30 days per month)
    int dueYear, dueMonth, dueDay;
    int endYear, endMonth, endDay;
    char dash1, dash2;

    std::stringstream dueStream(dueDate);
    dueStream >> dueYear >> dash1 >> dueMonth >> dash2 >> dueDay;

    std::stringstream endStream(endDate);
    endStream >> endYear >> dash1 >> endMonth >> dash2 >> endDay;

    int dueDays = dueYear * 365 + dueMonth * 30 + dueDay;
    int endDays = endYear * 365 + endMonth * 30 + endDay;

    int overdueDays = endDays - dueDays;
    return overdueDays > 0 ? overdueDays : 0;
}

double Loan::calculateLateFee(double feePerDay) const {
    int overdueDays = calculateOverdueDays();
    return static_cast<double>(overdueDays) * feePerDay;
}

void Loan::approve() {
    approvalStatus = "APPROVED";
    status = "Active";
}

void Loan::reject() {
    approvalStatus = "REJECTED";
    status = "Rejected";
}

void Loan::markAsReturned() {
    returnDate = getCurrentDate();
    lateFee = calculateLateFee(LATE_FEE_PER_DAY);
    status = "Returned";

    if (lateFee > 0) {
        std::cout << "Canh bao: Sach tra muon " << calculateOverdueDays()
            << " ngay. Phi phat: " << lateFee << " VND" << std::endl;
    }
}

void Loan::displayInfo() const {
    std::cout << "=== THONG TIN MUON SACH ===" << std::endl;
    std::cout << "Ma muon: " << loanId << std::endl;
    std::cout << "Ma thanh vien: " << memberId << std::endl;
    std::cout << "Ma sach: " << bookId << std::endl;
    std::cout << "Ngay muon: " << borrowDate << std::endl;
    std::cout << "Han tra: " << dueDate << std::endl;
    std::cout << "Ngay tra: " << (returnDate.empty() ? "Chua tra" : returnDate) << std::endl;
    std::cout << "Loai yeu cau: " << requestType << std::endl;
    std::cout << "Trang thai: " << status << std::endl;
    std::cout << "Trang thai duyet: " << approvalStatus << std::endl;

    if (isOverdue()) {
        std::cout << "Tinh trang: QUA HAN (" << calculateOverdueDays() << " ngay)" << std::endl;
        if (lateFee > 0) {
            std::cout << "Phi phat: " << lateFee << " VND" << std::endl;
        }
    }
    else {
        std::cout << "Tinh trang: Dung han" << std::endl;
    }
    std::cout << "========================" << std::endl;
}