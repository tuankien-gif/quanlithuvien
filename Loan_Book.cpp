#include "Loan_Book.h"

Loan_Book::Loan_Book(int loanId, int bookId, int sLuong)
{
    loanId = loanId;
    bookId = bookId;
    quantity = sLuong;
    fine = 0;
}

int Loan_Book::getLoanId()
{
    return loanId;
}

int Loan_Book::getBookId()
{
    return bookId;
}

int Loan_Book::getQuantity()
{
    return quantity;
}

double Loan_Book::getFine()
{
    return fine;
}

void Loan_Book::calculateFine(int overdueDays)
{
    if (overdueDays <= 3)
    { // nếu số ngày trễ dưới 3 ngày thì phạt 5k/1 ngày
        fine = overdueDays * 5000;
    }
    else if (overdueDays <= 7) // dưới 7 ngày thì phạt 10k/1 ngày
    {
        fine = overdueDays * 10000;
    }
    else
    { // nhiều hơn 7 ngày thì 20k/1 ngày
        fine = overdueDays * 20000;
    }
}
