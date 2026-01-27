#ifndef CONFIG_H
#define CONFIG_H

#define _CRT_SECURE_NO_WARNINGS

// Cấu hình hệ thống
const int MAX_BORROW_DAYS = 14;
const int MAX_RESERVATION_DAYS = 7;
const int MAX_BOOKS_PER_MEMBER = 5;
const double LATE_FEE_PER_DAY = 5000.0;
const int MAX_LOGIN_ATTEMPTS = 5;
const int MAX_NOTIFICATIONS = 100;

// Hàm tiện ích
#include <ctime>
#include <sstream>
#include <iomanip>
#include <string>

inline std::string getCurrentDate() {
    time_t now = time(0);
    tm localTime;
#ifdef _WIN32
    localtime_s(&localTime, &now);
#else
    localtime_r(&now, &localTime);
#endif
    std::stringstream ss;
    ss << (localTime.tm_year + 1900) << "-"
        << std::setw(2) << std::setfill('0') << (localTime.tm_mon + 1) << "-"
        << std::setw(2) << std::setfill('0') << localTime.tm_mday;
    return ss.str();
}

inline std::string getCurrentDateTime() {
    time_t now = time(0);
    tm localTime;
#ifdef _WIN32
    localtime_s(&localTime, &now);
#else
    localtime_r(&now, &localTime);
#endif
    std::stringstream ss;
    ss << (localTime.tm_year + 1900) << "-"
        << std::setw(2) << std::setfill('0') << (localTime.tm_mon + 1) << "-"
        << std::setw(2) << std::setfill('0') << localTime.tm_mday << " "
        << std::setw(2) << std::setfill('0') << localTime.tm_hour << ":"
        << std::setw(2) << std::setfill('0') << localTime.tm_min << ":"
        << std::setw(2) << std::setfill('0') << localTime.tm_sec;
    return ss.str();
}

#endif // CONFIG_H