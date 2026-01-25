#include "../include/Reservation.h"
#include <iomanip>

Reservation::Reservation(int rId, int uId) 
    : reservationId(rId), userId(uId) {
    this->reservedDate = std::time(nullptr); // Current time
    this->status = ReservationStatus::WAITING;
}

int Reservation::getReservationId() const { return reservationId; }
int Reservation::getUserId() const { return userId; }
ReservationStatus Reservation::getStatus() const { return status; }

void Reservation::setStatus(ReservationStatus newStatus) {
    this->status = newStatus;
}

std::string Reservation::getStatusString() const {
    switch (status) {
        case ReservationStatus::WAITING: return "WAITING";
        case ReservationStatus::NOTIFIED: return "NOTIFIED";
        case ReservationStatus::CANCELLED: return "CANCELLED";
        case ReservationStatus::COMPLETED: return "COMPLETED";
        default: return "UNKNOWN";
    }
}

void Reservation::display() const {
    char dateBuffer[26];
    ctime_s(dateBuffer, sizeof(dateBuffer), &reservedDate);
    
    std::cout << "--------------------------------------------------\n";
    std::cout << "Reservation ID: " << reservationId 
              << " | User ID: " << userId 
              << " | Status: " << getStatusString() << "\n"
              << "Date: " << dateBuffer;
}
// updated