#ifndef GROUPBOOKING_H
#define GROUPBOOKING_H

#include "Seat.h"
#include <vector>
#include <memory>
#include <algorithm>
#include <mutex>
#include <string>

class GroupBooking {
private:
    std::vector<std::shared_ptr<Seat>>& allSeats;
    mutable std::mutex bookingMutex;

public:
    GroupBooking(std::vector<std::shared_ptr<Seat>>& seats);

    std::vector<int> findAdjacentSeats(int numSeats, int preferredStart = -1);
    bool reserveAdjacentSeats(const std::string& userId, int numSeats, int preferredStart = -1);
    bool reserveMultipleSeats(const std::string& userId, const std::vector<int>& seatNumbers);
    bool checkGroupAvailability(const std::vector<int>& seatNumbers) const;
};

#endif // GROUPBOOKING_H
