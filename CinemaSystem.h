#ifndef CINEMASYSTEM_H
#define CINEMASYSTEM_H

#include "Reservation.h"
#include "GroupBooking.h"
#include <memory>
#include <thread>
#include <atomic>
#include <vector>
#include <string>

class CinemaSystem {
private:
    int hallCapacity;
    std::atomic<bool> systemRunning;
    std::unique_ptr<ReservationSystem> reservationSystem;
    std::unique_ptr<GroupBooking> groupBooking;
    std::thread processingThread;

public:
    CinemaSystem(int capacity);
    ~CinemaSystem();

    void startSystem();
    void stopSystem();

    bool reserveSeat(const std::string& userId, int seatNumber);
    bool reserveGroupSeats(const std::string& userId, int numSeats, int preferredStart = -1);
    bool reserveSpecificSeats(const std::string& userId, const std::vector<int>& seatNumbers);

    void displayStatus() const;
    void showStatistics() const;
    int getAvailableSeats() const;

    const std::vector<std::shared_ptr<Seat>>& getSeats() const { return reservationSystem->seats; }
    int getHallCapacity() const { return hallCapacity; }
    int getTotalRequests() const { return reservationSystem->totalRequests; }
    int getSuccessfulReservations() const { return reservationSystem->successfulReservations; }
    int getFailedReservations() const { return reservationSystem->failedReservations; }

    void simulateUserActivity(int numUsers, int durationSeconds);

private:
    void runSimulation(int numUsers, int durationSeconds);
};

#endif // CINEMASYSTEM_H
