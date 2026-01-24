#ifndef LOAN_H
#define LOAN_H

#include <string>
#include <memory>
#include <ctime>

class Loan 
{
public:
    Loan();
    ~Loan() = default;
    void createLoan();
    double calculateFine();

    int loanId;
    std::time_t loanDate;
    std::time_t dueDate;
    std::time_t returnDate;
    double fine;
};

#endif // LOAN_H
