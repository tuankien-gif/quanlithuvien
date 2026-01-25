#ifndef RESERVATION_BOOK_H
#define RESERVATION_BOOK_H

class ReservationBook {
private:
    int reservationId; // FK: Reservation ID
    int bookId;        // FK: Book ID

public:
    ReservationBook(int rId, int bId);

    int getReservationId() const;
    int getBookId() const;
};

#endif
// updated