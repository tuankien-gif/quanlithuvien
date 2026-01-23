#include "User.h"
#include <string>

class Member : public User 
{
public:
    Member();
    ~Member() override = default;

    bool borrowBook();
    bool returnBook();
    bool reserveBook();
    std::string memberCode;
};

#endif 
