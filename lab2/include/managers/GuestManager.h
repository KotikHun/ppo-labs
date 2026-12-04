#pragma once

#include "Guest.h"
#include "GuestNotFoundException.h"
#include <iostream>
#include <memory>
#include <vector>

/**
 * @brief Manages all guests in the hotel.
 */
class GuestManager {
private:
    std::vector<std::unique_ptr<Guest>> guests;

public:
    GuestManager();
    GuestManager(const GuestManager&) = delete;
    GuestManager& operator=(const GuestManager&) = delete;
    ~GuestManager();

    void addGuest(std::unique_ptr<Guest> guest);
    void addGuest(const Guest& guest);
    Guest* findGuestById(const Id& id);
    void removeGuest(const Id& id);

    bool hasGuest(const Id& id) const;
    size_t countVipGuests() const;

    void printAllGuests() const;
    size_t getGuestCount() const;
};