#include "../include/HashUtil.h"
#include <sstream>
#include <iomanip>

namespace HashUtil {
    std::string simpleHash(const std::string& input) {
        // DJB2 hash algorithm
        unsigned long hash = 5381;
        for (char c : input) {
            hash = ((hash << 5) + hash) + c; // hash * 33 + c
        }
        
        std::stringstream ss;
        ss << std::hex << std::setw(8) << std::setfill('0') << hash;
        return ss.str();
    }
}
