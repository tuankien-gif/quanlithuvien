#include "../include/ReservationBook.h"

ReservationBook::ReservationBook(int rId, int bId) 
    : reservationId(rId), bookId(bId) {
}

int ReservationBook::getReservationId() const {
    return reservationId;
}

int ReservationBook::getBookId() const {
    return bookId;
}
// updated