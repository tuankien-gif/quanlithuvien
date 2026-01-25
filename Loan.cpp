#include "Loan.h"

Loan::Loan()
{
    loanId = 0;
    fine = 0;
    status = DANG_MUON;
}

Loan::Loan(int id, tm lDate, tm reDate)
{
    loanId = id;
    loanDate = lDate;
    dueDate = reDate;
    fine = 0;
    status = DANG_MUON;
}

void Loan::createLoan()
{
    time_t now = time(nullptr);  // lấy thời gian hiện tại
    loanDate = *localtime(&now); // gán ngày mượn

    fine = 0;           // reset tiền phạt
    status = DANG_MUON; // trạng thái đang mượn
}

void Loan::markReturned(tm reDate)
{
    returnDate = reDate; // lưu ngày trả

    if (isOverdue(returnDate)) // kiểm tra trễ
    {
        status = QUA_HAN;
        calculateFine(); // tính phạt
    }
    else
    {
        status = DA_TRA; // trả đúng hạn
        fine = 0;
    }
}

double Loan::calculateFine()
{
    int overdueDays = getOverdueDays(returnDate); // lấy số ngày trễ

    fine = 0; // reset tổng tiền phạt

    for (auto &d : ds_SachMuon) // duyệt từng sách
    {
        d.calculateFine(overdueDays); // tính phạt cho từng sách
        fine += d.getFine();
    }
    return fine;
}

void Loan::updateStatus()
{
    if (status == DA_TRA) // đã trả thì không cập nhật
    {
        return;
    }
    time_t now = time(nullptr); // lấy thời gian hiện tại
    tm currentDate = *localtime(&now);
    if (isOverdue(currentDate)) // nếu trễ hạn
        status = QUA_HAN;       // cập nhật quá hạn
    else
        status = DANG_MUON; // vẫn đang mượn
}

bool Loan::isOverdue(tm date)
{
    if (date.tm_year > dueDate.tm_year)
        return true;

    if (date.tm_year == dueDate.tm_year &&
        date.tm_mon > dueDate.tm_mon)
        return true;

    if (date.tm_year == dueDate.tm_year &&
        date.tm_mon == dueDate.tm_mon &&
        date.tm_mday > dueDate.tm_mday)
        return true;

    return false;
}

int Loan::getOverdueDays(tm date)
{
    if (!isOverdue(date)) // nếu không trễ trả về 0 ngày
    {
        return 0;
    }

    int countDays = 0;                                   // biến lưu lại số ngày đã trễ
    countDays += (date.tm_year - dueDate.tm_year) * 365; // đổi năm ra ngày
    countDays += (date.tm_mon - dueDate.tm_mon) * 30;    // đổi tháng ra ngày
    countDays += (date.tm_mday - dueDate.tm_mday);       // cộng ngày lẻ
    return countDays;
}

bool Loan::addBook(Book &book, int quantity)
{
    if (!book.isAvailable()) // sách không mượn được
        return false;

    if (book.getQuantity() < quantity) // không đủ số lượng
        return false;

    for (int i = 0; i < quantity; i++) // trừ sách trong kho
        book.borrowBook();

    Loan_Book lb(loanId, book.getBookId(), quantity);
    ds_SachMuon.push_back(lb); // thêm vào danh sách

    return true;
}

int Loan::getLoanId()
{
    return loanId;
}

double Loan::getFine()
{
    return fine;
}

loanStatus Loan::getStatus()
{
    return status;
}
