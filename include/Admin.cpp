#include "Admin.h"
#include <iostream>

Admin::Admin() {}

Admin::Admin(int id, std::string fullName, std::string email,
    std::string password, std::string phone)
    : User(id, fullName, email, password, "Admin", phone) {
}

void Admin::addReport(const Report& report) {
    reports.push_back(report);
}

void Admin::viewAllReports() const {
    for (const auto& r : reports) {
        std::cout << "Report ID: " << r.getReportId() << std::endl;
        std::cout << "User Name: " << r.getFullName() << std::endl;
        std::cout << "Email: " << r.getEmail() << std::endl;
        std::cout << "Type: " << r.getReportType() << std::endl;
        std::cout << "Content: " << r.getContent() << std::endl;
        std::cout << "Date: " << r.getCreatedDate() << std::endl;
        std::cout << "--------------------------\n";
    }
}

int Admin::getTotalReports() const {
    return reports.size();
}

