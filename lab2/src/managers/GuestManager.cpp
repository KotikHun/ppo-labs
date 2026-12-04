#include "GuestManager.h"
#include "VipGuest.h"
#include <iostream>

using namespace std;

GuestManager::GuestManager() = default;
GuestManager::~GuestManager() = default;

void GuestManager::addGuest(std::unique_ptr<Guest> guest) {
    if (guest) {
        guests.push_back(std::move(guest));
    }
}

void GuestManager::addGuest(const Guest& guest) {
    guests.push_back(std::make_unique<Guest>(guest));
}

Guest* GuestManager::findGuestById(const Id& id) {
    for (const auto& guest : guests) {
        if (guest->getId() == id) {
            return guest.get();
        }
    }
    throw GuestNotFoundException("Guest with this ID was not found.");
}

void GuestManager::removeGuest(const Id& id) {
    for (size_t i = 0; i < guests.size(); ++i) {
        if (guests[i]->getId() == id) {
            guests.erase(guests.begin() + i);
            return;
        }
    }
    throw GuestNotFoundException("Guest with this ID was not found.");
}

bool GuestManager::hasGuest(const Id& id) const {
    for (const auto& guest : guests) {
        if (guest->getId() == id) {
            return true;
        }
    }
    return false;
}

size_t GuestManager::countVipGuests() const {
    size_t count = 0;
    for (const auto& guest : guests) {
        if (dynamic_cast<const VipGuest*>(guest.get()) != nullptr) {
            count++;
        }
    }
    return count;
}

void GuestManager::printAllGuests() const {
    cout << "--- All Guests ---" << endl;
    if (guests.empty()) {
        cout << "No guests found." << endl;
        return;
    }
    for (const auto& guest : guests) {
        cout << guest->toString() << endl;
    }
    cout << "-------------------" << endl;
}

size_t GuestManager::getGuestCount() const {
    return guests.size();
}