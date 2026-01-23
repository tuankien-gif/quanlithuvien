#include <string>

class User 
{
public:
    User() = default;
    virtual ~User() = default;

    bool login();
    void logout();
    void updateProfile();
};

#endif 
