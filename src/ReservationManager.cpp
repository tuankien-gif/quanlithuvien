#include "../include/ReservationManager.h"
#include <iostream>

ReservationManager::ReservationManager() {
    nextId = 1;
}

void ReservationManager::createReservation(int userId, std::vector<int> bookIds) {
    if (bookIds.empty()) {
        std::cout << "Error: No books selected for reservation!\n";
        return;
    }

    // 1. Create Header
    int currentResId = nextId++;
    Reservation newRes(currentResId, userId);
    reservationStore.push_back(newRes);

    // 2. Create Details
    for (int bId : bookIds) {
        ReservationBook resBook(currentResId, bId);
        reservationBookStore.push_back(resBook);
    }

    std::cout << "[Success] Created Reservation #" << currentResId 
              << " for User ID " << userId 
              << " with " << bookIds.size() << " books.\n";
}

bool ReservationManager::cancelReservation(int resId) {
    for (auto& res : reservationStore) {
        if (res.getReservationId() == resId) {
            if (res.getStatus() == ReservationStatus::WAITING) {
                res.setStatus(ReservationStatus::CANCELLED);
                std::cout << "[Success] Cancelled Reservation #" << resId << "\n";
                return true;
            } else {
                std::cout << "[Failed] Reservation #" << resId << " is not in WAITING status.\n";
                return false;
            }
        }
    }
    std::cout << "[Error] Reservation #" << resId << " not found.\n";
    return false;
}

void ReservationManager::showBooksInReservation(int resId) const {
    std::cout << "   -> Selected Books: ";
    bool hasBook = false;
    for (const auto& rb : reservationBookStore) {
        if (rb.getReservationId() == resId) {
            std::cout << "[BookID: " << rb.getBookId() << "] ";
            hasBook = true;
        }
    }
    if (!hasBook) std::cout << "(Empty)";
    std::cout << "\n";
}

void ReservationManager::showAllReservations() const {
    std::cout << "\nRESERVATION LIST (ADMIN)\n";
    for (const auto& res : reservationStore) {
        res.display();
        showBooksInReservation(res.getReservationId());
    }
}
// updated