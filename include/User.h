#include <string>
#include <memory>

class User 
{
public:
    User();
    virtual ~User() = default;

    void login();
    void logout();
    void updateProfile();

    int userId;
    std::string fullName;
    std::string email;
    std::string phone;
    std::string password;
    std::string role;   
    std::string status; 
};
#endif 
