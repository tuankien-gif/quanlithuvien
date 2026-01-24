#ifndef RESERVATION_H
#define RESERVATION_H

#include <string>
#include <ctime>
#include <memory>

class Reservation 
{
public:
    Reservation();
    ~Reservation() = default;

    int reservationId;
    std::time_t reserveDate;
    std::string status; 
};

#endif // RESERVATION_H
