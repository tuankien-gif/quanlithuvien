#pragma once
#include <string>
using namespace std;

class Loan_Book
{
private:
    int loanId;   // mã phiếu mượn
    int bookId;   // mã sách
    int quantity; // số lượng mượn
    double fine;  // tiền phạt của sách này

public:
    // constructor
    Loan_Book(int loanId, int bookId, int sLuong);

    // get - set
    int getLoanId();
    int getBookId();
    int getQuantity();
    double getFine();

    // functions
    void calculateFine(int overdueDays); // tính tiền phạt
};
