#include "GroupBooking.h"
#include <iostream>
#include <algorithm>

GroupBooking::GroupBooking(std::vector<std::shared_ptr<Seat>>& seats)
    : allSeats(seats) {}

std::vector<int> GroupBooking::findAdjacentSeats(int numSeats, int /*preferredStart*/) {
    std::vector<int> availableGroup;

    if (numSeats <= 0 || numSeats > static_cast<int>(allSeats.size())) {
        return availableGroup;
    }

    for (int start = 0; start <= static_cast<int>(allSeats.size()) - numSeats; start++) {
        bool allAvailable = true;

        for (int i = 0; i < numSeats; i++) {
            if (!allSeats[start + i]->isAvailable()) {
                allAvailable = false;
                break;
            }
        }

        if (allAvailable) {
            for (int i = 0; i < numSeats; i++) {
                availableGroup.push_back(start + i + 1);
            }
            break;
        }
    }

    return availableGroup;
}

bool GroupBooking::reserveAdjacentSeats(const std::string& userId, int numSeats, int preferredStart) {
    auto seatNumbers = findAdjacentSeats(numSeats, preferredStart);
    if (seatNumbers.empty()) {
        std::cout << "✗ Aucun groupe de " << numSeats << " sièges adjacents disponible" << std::endl;
        return false;
    }

    std::cout << "✓ Groupe trouvé: sièges ";
    for (int seat : seatNumbers) {
        std::cout << seat << " ";
    }
    std::cout << std::endl;

    return reserveMultipleSeats(userId, seatNumbers);
}

bool GroupBooking::reserveMultipleSeats(const std::string& userId, const std::vector<int>& seatNumbers) {
    if (seatNumbers.empty()) {
        return false;
    }

    std::vector<int> sortedSeats = seatNumbers;
    std::sort(sortedSeats.begin(), sortedSeats.end());

    for (int seatNum : sortedSeats) {
        if (seatNum < 1 || seatNum > static_cast<int>(allSeats.size())) {
            std::cout << "✗ Siège " << seatNum << " invalide" << std::endl;
            return false;
        }

        if (!allSeats[seatNum - 1]->isAvailable()) {
            std::cout << "✗ Siège " << seatNum << " déjà occupé" << std::endl;
            return false;
        }
    }

    bool allReserved = true;
    std::vector<int> reservedSeats;

    for (int seatNum : sortedSeats) {
        if (allSeats[seatNum - 1]->tryReserve(userId)) {
            reservedSeats.push_back(seatNum);
        } else {
            allReserved = false;
            break;
        }
    }

    if (!allReserved) {
        for (int seatNum : reservedSeats) {
            allSeats[seatNum - 1]->release();
        }
        std::cout << "✗ Réservation groupe échouée - annulation" << std::endl;
        return false;
    }

    std::cout << "✓ Réservation groupe réussie pour " << userId << std::endl;
    return true;
}

bool GroupBooking::checkGroupAvailability(const std::vector<int>& seatNumbers) const {
    for (int seatNum : seatNumbers) {
        if (seatNum < 1 || seatNum > static_cast<int>(allSeats.size()) ||
            !allSeats[seatNum - 1]->isAvailable()) {
            return false;
        }
    }
    return true;
}
