#ifndef RESERVATION_MANAGER_H
#define RESERVATION_MANAGER_H

#include <vector>
#include "Reservation.h"
#include "ReservationBook.h" // Must include the separate file

class ReservationManager {
private:
    // Manage Reservation Headers
    std::vector<Reservation> reservationStore;
    
    // Manage Reservation Details (Books)
    std::vector<ReservationBook> reservationBookStore; 
    
    int nextId; // Auto-increment ID

public:
    ReservationManager();

    // Create a reservation for a user with multiple books
    void createReservation(int userId, std::vector<int> bookIds);

    // Cancel a reservation
    bool cancelReservation(int resId);

    // Show all reservations (Admin view)
    void showAllReservations() const;

    // Helper: Show books belonging to a reservation
    void showBooksInReservation(int resId) const;
};

#endif
// updated