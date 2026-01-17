#ifndef SEAT_H
#define SEAT_H

#include <string>
#include <mutex>
#include <chrono>

class Seat {
private:
    int seatNumber;
    bool available;
    std::string reservedBy;
    std::chrono::system_clock::time_point reservationTime;
    mutable std::mutex seatMutex;

public:
    Seat(int number);

    int getSeatNumber() const;
    bool isAvailable() const;
    std::string getReservedBy() const;
    std::chrono::system_clock::time_point getReservationTime() const;

    bool reserve(const std::string& userId);
    bool release();
    bool tryReserve(const std::string& userId);

    std::string toString() const;
};

#endif // SEAT_H
