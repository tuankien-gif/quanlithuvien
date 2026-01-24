#include "Loan.h"

Loan::Loan()
{
    loanId = 0;         // mã lượt mượn
    fine = 0;           // tiền phạt ban đầu
    status = DANG_MUON; // mặc định đang mượn
}

Loan::Loan(int id, tm lDate, tm reDate)
{
    loanId = id;        // gán mã lượt mượn
    loanDate = lDate;   // ngày mượn
    dueDate = reDate;   // ngày phải trả
    fine = 0;           // chưa có phạt
    status = DANG_MUON; // trạng thái ban đầu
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
    returnDate = reDate;   // lưu ngày trả thực tế
    updateStatus();        // cập nhật trạng thái
    if (status == QUA_HAN) // nếu trả trễ
    {
        calculateFine(); // tính tiền phạt
    }
    status = DA_TRA; // đánh dấu đã trả
}

double Loan::calculateFine()
{
    time_t now = time(nullptr); // lấy thời gian hiện tại
    tm currentDate = *localtime(&now);

    int overDueDays = getOverdueDays(currentDate); // lấy số ngày trễ

    if (overDueDays <= 3)
    { // nếu số ngày trễ dưới 3 ngày thì phạt 5k/1 ngày
        return overDueDays * 5000;
    }
    else if (overDueDays <= 7) // dưới 7 ngày thì phạt 10k/1 ngày
    {
        return overDueDays * 10000;
    }
    else
    { // nhiều hơn 7 ngày thì 20k/1 ngày
        return overDueDays * 20000;
    }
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

bool Loan::isOverdue(tm currentDate)
{
    if (currentDate.tm_year > dueDate.tm_year)
        return true;

    if (currentDate.tm_year == dueDate.tm_year &&
        currentDate.tm_mon > dueDate.tm_mon)
        return true;

    if (currentDate.tm_year == dueDate.tm_year &&
        currentDate.tm_mon == dueDate.tm_mon &&
        currentDate.tm_mday > dueDate.tm_mday)
        return true;

    return false;
}

int Loan::getOverdueDays(tm currentDate)
{
    if (!isOverdue(currentDate)) // nếu không trễ trả về 0 ngày
    {
        return 0;
    }

    int countDays = 0;                                          // biến lưu lại số ngày đã trễ
    countDays += (currentDate.tm_year - dueDate.tm_year) * 365; // đổi năm ra ngày
    countDays += (currentDate.tm_mon - dueDate.tm_mon) * 30;    // đổi tháng ra ngày
    countDays += (currentDate.tm_mday - dueDate.tm_mday);       // cộng ngày lẻ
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
