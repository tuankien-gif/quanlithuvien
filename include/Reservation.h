#ifndef RESERVATION_H
#define RESERVATION_H

#include <string>
#include <ctime>
#include <iostream>

// Reservation Status Enum
enum class ReservationStatus {
    WAITING,    // Pending approval
    NOTIFIED,   // Book is available
    CANCELLED,  // Cancelled by user
    COMPLETED   // Completed (Loan created)
};

class Reservation {
private:
    int reservationId;
    int userId;          // User ID only
    std::time_t reservedDate;
    ReservationStatus status;

public:
    // Constructor
    Reservation(int rId, int uId);

    // Getters
    int getReservationId() const;
    int getUserId() const;
    ReservationStatus getStatus() const;
    std::string getStatusString() const;

    // Setters
    void setStatus(ReservationStatus newStatus);

    // Display basic info
    void display() const;
};

#endif
// updated