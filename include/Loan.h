#include <string>
#include <ctime>

using namespace std;

enum loanStatus
{
    DANG_MUON,
    QUA_HAN,
    DA_TRA
};
class Loan
{
private:
    int loanId;
    tm loanDate;       // ngày mượn
    tm dueDate;        // ngày trả
    tm returnDate;     // ngày trả thực tế
    double fine;       // tiền phạt (nếu trả trễ)
    loanStatus status; // trạng thái
public:
    // contructor
    Loan();
    Loan(int id, tm lDate, tm reDate);
    // function
    void createLoan();                  // tạo lượt mượn
    void markReturned(tm returnDate);   // đánh dấu lại lượt mượn đã trả
    double calculateFine();             // tính tiền phạt
    void updateStatus();                // cập nhật lại trạng thái
    bool isOverdue(tm currentDate);     // kiểm tra hạn
    int getOverdueDays(tm currentDate); // tính số ngày trả trễ (nếu có)

    // get - set
    int getLoanId();
    double getFine();
    loanStatus getStatus();
};
