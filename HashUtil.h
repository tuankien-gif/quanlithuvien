#ifndef HASH_UTIL_H
#define HASH_UTIL_H

#include <string>

namespace HashUtil {
    /**
     * @brief A simple hash function for demonstration.
     * In a production environment, use a robust library like OpenSSL or Argon2.
     * @param input The plain text string.
     * @return The hashed hex string.
     */
    std::string simpleHash(const std::string& input);
}

#endif // HASH_UTIL_H
