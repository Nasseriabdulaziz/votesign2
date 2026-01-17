#ifndef RESERVATION_H
#define RESERVATION_H

#include "Seat.h"
#include <queue>
#include <vector>
#include <memory>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <string>
#include <unordered_map>

class ReservationSystem {
public:
    std::vector<std::shared_ptr<Seat>> seats;

private:
    std::queue<std::pair<std::string, int>> requestQueue;
    mutable std::mutex queueMutex;
    std::condition_variable queueCondition;
    std::atomic<bool> systemRunning;
    int totalSeats;
    std::unordered_map<std::string, std::vector<int>> clientReservations;
    mutable std::mutex clientReservationsMutex;

public:
    std::atomic<int> successfulReservations;
    std::atomic<int> failedReservations;
    std::atomic<int> totalRequests;

    ReservationSystem(int numSeats);
    ~ReservationSystem();

    bool requestSeat(const std::string& userId, int seatNumber);
    bool requestMultipleSeats(const std::string& userId, const std::vector<int>& seatNumbers);

    void startProcessing();
    void stopProcessing();
    void processRequests();

    void displayStatistics() const;
    void displayClientReservations() const;
    void displaySeatMap() const;
    int getAvailableSeatsCount() const;

    void registerMultipleReservations(const std::string& userId, const std::vector<int>& seatNumbers);
    void displayReservationsWithTimestamps() const;

private:
    void processSingleRequest(const std::string& userId, int seatNumber);
    bool processMultipleSeatsAtomic(const std::string& userId, const std::vector<int>& seatNumbers);
    std::string formatTime(const std::chrono::system_clock::time_point& time) const;
};

#endif // RESERVATION_H
