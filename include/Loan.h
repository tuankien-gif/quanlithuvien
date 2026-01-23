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
    std::string status; 
    std::shared_ptr<Book> book;
};

#endif 

