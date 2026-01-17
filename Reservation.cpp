#include "Reservation.h"
#include <iostream>
#include <chrono>
#include <random>
#include <thread>
#include <unordered_map>
#include <iomanip>
#include <sstream>

ReservationSystem::ReservationSystem(int numSeats)
    : systemRunning(false), totalSeats(numSeats),
      successfulReservations(0), failedReservations(0), totalRequests(0) {

    for (int i = 0; i < numSeats; i++) {
        seats.push_back(std::make_shared<Seat>(i + 1));
    }
}

ReservationSystem::~ReservationSystem() {
    stopProcessing();
}

std::string ReservationSystem::formatTime(const std::chrono::system_clock::time_point& time) const {
    auto time_t = std::chrono::system_clock::to_time_t(time);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        time.time_since_epoch()) % 1000;

    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t), "%H:%M:%S");
    ss << "." << std::setfill('0') << std::setw(3) << ms.count();
    return ss.str();
}

bool ReservationSystem::requestSeat(const std::string& userId, int seatNumber) {
    if (seatNumber < 1 || seatNumber > totalSeats) {
        return false;
    }

    {
        std::lock_guard<std::mutex> lock(queueMutex);
        requestQueue.push({userId, seatNumber});
        totalRequests++;
    }

    queueCondition.notify_one();
    return true;
}

void ReservationSystem::startProcessing() {
    systemRunning = true;
}

void ReservationSystem::stopProcessing() {
    {
        std::lock_guard<std::mutex> lock(queueMutex);
        systemRunning = false;
    }
    queueCondition.notify_all();
}

void ReservationSystem::processRequests() {
    while (true) {
        std::pair<std::string, int> request;

        {
            std::unique_lock<std::mutex> lock(queueMutex);

            queueCondition.wait(lock, [this]() {
                return !requestQueue.empty() || !systemRunning;
            });

            if (!systemRunning && requestQueue.empty()) {
                break;
            }

            if (!requestQueue.empty()) {
                request = requestQueue.front();
                requestQueue.pop();
            } else {
                continue;
            }
        }

        processSingleRequest(request.first, request.second);
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    std::cout << "Thread de traitement terminé." << std::endl;
}

void ReservationSystem::processSingleRequest(const std::string& userId, int seatNumber) {
    if (seatNumber < 1 || seatNumber > totalSeats) {
        failedReservations++;
        return;
    }

    auto& seat = seats[seatNumber - 1];
    if (seat->reserve(userId)) {
        successfulReservations++;

        {
            std::lock_guard<std::mutex> lock(clientReservationsMutex);
            clientReservations[userId].push_back(seatNumber);
        }

        auto reservationTime = seat->getReservationTime();
        std::cout << "✓ Réservation réussie: User " << userId
                  << " -> Siège " << seatNumber
                  << " à " << formatTime(reservationTime) << std::endl;
    } else {
        failedReservations++;
        std::cout << "✗ Échec réservation: User " << userId
                  << " -> Siège " << seatNumber << " (déjà pris)" << std::endl;
    }
}

void ReservationSystem::displaySeatMap() const {
    std::cout << "\n=== PLAN DES SIÈGES (" << getAvailableSeatsCount() << "/" << totalSeats << " disponibles) ===" << std::endl;

    for (size_t i = 0; i < seats.size(); ++i) {
        std::cout << "[" << (i + 1) << ":";
        if (seats[i]->isAvailable()) {
            std::cout << "DISP] ";
        } else {
            std::cout << "OCCU] ";
        }

        if ((i + 1) % 10 == 0) {
            std::cout << std::endl;
        }
    }
    std::cout << std::endl;
    std::cout << "Légende: [NUM:DISP] = Disponible, [NUM:OCCU] = Occupé" << std::endl;
}

void ReservationSystem::displayClientReservations() const {
    std::lock_guard<std::mutex> lock(clientReservationsMutex);

    std::cout << "\n=== RÉSERVATIONS PAR CLIENT ===" << std::endl;

    if (clientReservations.empty()) {
        std::cout << "Aucune réservation client." << std::endl;
        return;
    }

    for (const auto& clientEntry : clientReservations) {
        const std::string& clientId = clientEntry.first;
        const std::vector<int>& reservedSeats = clientEntry.second;

        std::cout << "Client " << clientId << " : ";

        if (reservedSeats.empty()) {
            std::cout << "Aucun siège réservé";
        } else {
            std::cout << "Sièges ";
            for (size_t i = 0; i < reservedSeats.size(); ++i) {
                std::cout << reservedSeats[i];
                if (i < reservedSeats.size() - 1) {
                    std::cout << ", ";
                }
            }
        }
        std::cout << std::endl;
    }
}

void ReservationSystem::displayReservationsWithTimestamps() const {
    std::cout << "\n=== RÉSERVATIONS AVEC HORODATAGE ===" << std::endl;

    bool hasReservations = false;

    for (const auto& seat : seats) {
        if (!seat->isAvailable()) {
            hasReservations = true;
            auto reservationTime = seat->getReservationTime();
            std::cout << "• Siège " << std::setw(3) << seat->getSeatNumber()
                      << " - Client: " << std::setw(10) << std::left << seat->getReservedBy()
                      << " - Réservé à: " << formatTime(reservationTime) << std::endl;
        }
    }

    if (!hasReservations) {
        std::cout << "Aucune réservation pour le moment." << std::endl;
    }
}

void ReservationSystem::displayStatistics() const {
    std::cout << "\n=== STATISTIQUES DU SYSTÈME ===" << std::endl;
    std::cout << "Capacité totale: " << totalSeats << " sièges" << std::endl;
    std::cout << "Sièges disponibles: " << getAvailableSeatsCount() << std::endl;
    std::cout << "Sièges occupés: " << (totalSeats - getAvailableSeatsCount()) << std::endl;
    std::cout << "Requêtes totales: " << totalRequests << std::endl;
    std::cout << "Réservations réussies: " << successfulReservations << std::endl;
    std::cout << "Réservations échouées: " << failedReservations << std::endl;

    if (totalRequests > 0) {
        double successRate = (successfulReservations * 100.0) / totalRequests;
        std::cout << "Taux de succès: " << successRate << "%" << std::endl;
    }

    displayClientReservations();
    displayReservationsWithTimestamps();
}

int ReservationSystem::getAvailableSeatsCount() const {
    int count = 0;
    for (const auto& seat : seats) {
        if (seat->isAvailable()) {
            count++;
        }
    }
    return count;
}

bool ReservationSystem::requestMultipleSeats(const std::string& userId, const std::vector<int>& seatNumbers) {
    std::cout << "Requête multiple pour " << seatNumbers.size() << " sièges par " << userId << std::endl;
    return false;
}

bool ReservationSystem::processMultipleSeatsAtomic(const std::string& userId, const std::vector<int>& seatNumbers) {
    for (int seatNum : seatNumbers) {
        if (seatNum < 1 || seatNum > totalSeats || !seats[seatNum - 1]->isAvailable()) {
            return false;
        }
    }

    bool allSuccess = true;
    for (int seatNum : seatNumbers) {
        if (!seats[seatNum - 1]->reserve(userId)) {
            allSuccess = false;
            break;
        }
    }

    if (!allSuccess) {
        for (int seatNum : seatNumbers) {
            seats[seatNum - 1]->release();
        }
        failedReservations++;
    } else {
        successfulReservations++;

        {
            std::lock_guard<std::mutex> lock(clientReservationsMutex);
            for (int seatNum : seatNumbers) {
                clientReservations[userId].push_back(seatNum);
            }
        }
    }

    return allSuccess;
}

void ReservationSystem::registerMultipleReservations(const std::string& userId, const std::vector<int>& seatNumbers) {
    std::lock_guard<std::mutex> lock(clientReservationsMutex);
    for (int seatNum : seatNumbers) {
        clientReservations[userId].push_back(seatNum);
    }
}
