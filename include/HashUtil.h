#ifndef HASH_UTIL_H
#define HASH_UTIL_H

#include <string>

namespace HashUtil {
    std::string simpleHash(const std::string& input);
    std::string generateToken();
    bool verifyToken(const std::string& token);
}

#endif // HASH_UTIL_H