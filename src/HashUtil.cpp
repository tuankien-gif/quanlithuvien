#include "HashUtil.h"
#include <sstream>
#include <iomanip>
#include <random>
#include <ctime>
#include <algorithm>
#include <cctype>

namespace HashUtil {
    std::string simpleHash(const std::string& input) {
        unsigned long hash = 5381;
        for (char c : input) {
            hash = ((hash << 5) + hash) + static_cast<unsigned char>(c);
        }
        std::stringstream ss;
        ss << std::hex << std::setw(8) << std::setfill('0') << hash;
        return ss.str();
    }

    std::string generateToken() {
        const std::string chars =
            "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
        const int tokenLength = 32;

        std::string token;
        std::random_device rd;
        std::mt19937 generator(rd());
        std::uniform_int_distribution<> distribution(0, static_cast<int>(chars.size()) - 1);

        for (int i = 0; i < tokenLength; ++i) {
            token += chars[static_cast<size_t>(distribution(generator))];
        }

        return token;
    }

    bool verifyToken(const std::string& token) {
        if (token.length() != 32) return false;

        for (char c : token) {
            if (!std::isalnum(static_cast<unsigned char>(c))) return false;
        }

        return true;
    }
}