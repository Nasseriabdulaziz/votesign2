#include "CinemaSystem.h"
#include "UI.h"
#include <iostream>
#include <random>
#include <thread>
#include <chrono>

CinemaSystem::CinemaSystem(int capacity)
    : hallCapacity(capacity), systemRunning(false) {

    reservationSystem = std::make_unique<ReservationSystem>(capacity);
    groupBooking = std::make_unique<GroupBooking>(reservationSystem->seats);
}

CinemaSystem::~CinemaSystem() {
    stopSystem();
}

void CinemaSystem::startSystem() {
    if (systemRunning) {
        return;
    }

    systemRunning = true;
    reservationSystem->startProcessing();

    processingThread = std::thread(&ReservationSystem::processRequests, reservationSystem.get());
}

void CinemaSystem::stopSystem() {
    if (!systemRunning) {
        return;
    }

    systemRunning = false;
    reservationSystem->stopProcessing();

    if (processingThread.joinable()) {
        processingThread.join();
    }
}

bool CinemaSystem::reserveSeat(const std::string& userId, int seatNumber) {
    if (!systemRunning) {
        return false;
    }

    if (seatNumber < 1 || seatNumber > hallCapacity) {
        return false;
    }

    return reservationSystem->requestSeat(userId, seatNumber);
}

bool CinemaSystem::reserveGroupSeats(const std::string& userId, int numSeats, int preferredStart) {
    if (!systemRunning) {
        return false;
    }

    if (numSeats < 1 || numSeats > hallCapacity) {
        return false;
    }

    if (preferredStart != -1 && (preferredStart < 1 || preferredStart > hallCapacity)) {
        return false;
    }

    auto availableSeats = groupBooking->findAdjacentSeats(numSeats, preferredStart - 1);
    if (availableSeats.empty()) {
        std::cout << "✗ Aucun groupe de " << numSeats << " sièges adjacents disponible" << std::endl;
        reservationSystem->totalRequests++;
        reservationSystem->failedReservations++;
        return false;
    }

    reservationSystem->totalRequests++;

    bool success = groupBooking->reserveMultipleSeats(userId, availableSeats);

    if (success) {
        reservationSystem->registerMultipleReservations(userId, availableSeats);
        reservationSystem->successfulReservations++;
    } else {
        reservationSystem->failedReservations++;
    }

    return success;
}

bool CinemaSystem::reserveSpecificSeats(const std::string& userId, const std::vector<int>& seatNumbers) {
    if (!systemRunning) {
        return false;
    }

    if (seatNumbers.empty()) {
        return false;
    }

    for (int seat : seatNumbers) {
        if (seat < 1 || seat > hallCapacity) {
            return false;
        }
    }

    reservationSystem->totalRequests++;

    bool success = groupBooking->reserveMultipleSeats(userId, seatNumbers);

    if (success) {
        reservationSystem->registerMultipleReservations(userId, seatNumbers);
        reservationSystem->successfulReservations++;
    } else {
        reservationSystem->failedReservations++;
    }

    return success;
}

void CinemaSystem::displayStatus() const {
    if (!systemRunning) {
        return;
    }
    UI::displaySeatMap(reservationSystem->seats, hallCapacity);
}

void CinemaSystem::showStatistics() const {
    if (!systemRunning) {
        return;
    }
    reservationSystem->displayStatistics();
}

int CinemaSystem::getAvailableSeats() const {
    if (!systemRunning) {
        return 0;
    }
    return reservationSystem->getAvailableSeatsCount();
}

void CinemaSystem::simulateUserActivity(int numUsers, int durationSeconds) {
    if (!systemRunning) {
        return;
    }
    runSimulation(numUsers, durationSeconds);
}

void CinemaSystem::runSimulation(int numUsers, int durationSeconds) {
    std::vector<std::thread> userThreads;
    std::atomic<bool> simulationRunning{true};

    auto userFunction = [this, &simulationRunning](int userId) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> actionDist(0, 2);
        std::uniform_int_distribution<> seatDist(1, hallCapacity);
        std::uniform_int_distribution<> groupSizeDist(1, 4);
        std::uniform_int_distribution<> delayDist(100, 500);

        std::string userStr = "User_" + std::to_string(userId);

        while (simulationRunning) {
            int action = actionDist(gen);

            switch (action) {
                case 0: {
                    int seat = seatDist(gen);
                    this->reserveSeat(userStr, seat);
                    break;
                }
                case 1: {
                    int groupSize = groupSizeDist(gen);
                    this->reserveGroupSeats(userStr, groupSize);
                    break;
                }
                case 2: {
                    int numSeats = groupSizeDist(gen) % 3 + 1;
                    std::vector<int> specificSeats;
                    for (int i = 0; i < numSeats; i++) {
                        specificSeats.push_back(seatDist(gen));
                    }
                    this->reserveSpecificSeats(userStr, specificSeats);
                    break;
                }
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(delayDist(gen)));
        }
    };

    for (int i = 0; i < numUsers; ++i) {
        userThreads.emplace_back(userFunction, i);
    }

    auto progressFunction = [&simulationRunning, durationSeconds]() {
        for (int i = 0; i < durationSeconds && simulationRunning; ++i) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
            std::cout << "⏳ Simulation en cours: " << (i + 1) << "/" << durationSeconds << "s" << std::endl;
        }
    };

    std::thread progressThread(progressFunction);

    std::this_thread::sleep_for(std::chrono::seconds(durationSeconds));

    simulationRunning = false;

    for (auto& thread : userThreads) {
        if (thread.joinable()) {
            thread.join();
        }
    }

    if (progressThread.joinable()) {
        progressThread.join();
    }
}
