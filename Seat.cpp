#include "Seat.h"
#include <sstream>
#include <iomanip>

Seat::Seat(int number)
    : seatNumber(number), available(true), reservedBy("") {}

int Seat::getSeatNumber() const {
    return seatNumber;
}

bool Seat::isAvailable() const {
    std::lock_guard<std::mutex> lock(seatMutex);
    return available;
}

std::string Seat::getReservedBy() const {
    std::lock_guard<std::mutex> lock(seatMutex);
    return reservedBy;
}

std::chrono::system_clock::time_point Seat::getReservationTime() const {
    std::lock_guard<std::mutex> lock(seatMutex);
    return reservationTime;
}

bool Seat::reserve(const std::string& userId) {
    std::lock_guard<std::mutex> lock(seatMutex);

    if (available) {
        available = false;
        reservedBy = userId;
        reservationTime = std::chrono::system_clock::now();
        return true;
    }
    return false;
}

bool Seat::release() {
    std::lock_guard<std::mutex> lock(seatMutex);
    available = true;
    reservedBy = "";
    return true;
}

bool Seat::tryReserve(const std::string& userId) {
    if (seatMutex.try_lock()) {
        bool success = false;
        if (available) {
            available = false;
            reservedBy = userId;
            reservationTime = std::chrono::system_clock::now();
            success = true;
        }
        seatMutex.unlock();
        return success;
    }
    return false;
}

std::string Seat::toString() const {
    std::lock_guard<std::mutex> lock(seatMutex);
    std::stringstream ss;
    ss << "Siège " << seatNumber << " - ";
    ss << (available ? "Disponible" : "Réservé par " + reservedBy);
    return ss.str();
}
