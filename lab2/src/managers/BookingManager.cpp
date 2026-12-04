#include "BookingManager.h"
#include "InvalidDateException.h"

using namespace std;

BookingManager::BookingManager() {
}

BookingManager::~BookingManager() {
}

void BookingManager::makeReservation(const Id& guestId, const Id& roomId, const Date& startDate, const Date& endDate, const Money& totalAmount) {
    if (!startDate.isValid() || !endDate.isValid() || startDate > endDate) {
        throw InvalidDateException("Invalid reservation date range.");
    }
    for (const auto& res : reservations) {
        if (res.getRoomId() != roomId || res.getStatus() == BookingStatus::Cancelled) {
            continue;
        }
        if (startDate <= res.getEndDate() && endDate >= res.getStartDate()) {
            throw RoomAlreadyBookedException("Room is already booked for these dates.");
        }
    }
    reservations.emplace_back(guestId, roomId, startDate, endDate, totalAmount);
}

Reservation* BookingManager::findReservationById(const Id& id) {
    for (size_t i = 0; i < reservations.size(); ++i) {
        if (reservations[i].getId() == id) {
            return &reservations[i];
        }
    }
    throw ReservationNotFoundException("Reservation not found.");
}

void BookingManager::cancelReservation(const Id& id) {
    Reservation* res = findReservationById(id);
    res->setStatus(BookingStatus::Cancelled);
}

size_t BookingManager::getActiveReservationCount() const {
    size_t count = 0;
    for (const auto& res : reservations) {
        if (res.getStatus() != BookingStatus::Cancelled) {
            count++;
        }
    }
    return count;
}

bool BookingManager::hasActiveReservationForRoom(const Id& roomId) const {
    for (const auto& res : reservations) {
        if (res.getRoomId() == roomId && res.getStatus() != BookingStatus::Cancelled) {
            return true;
        }
    }
    return false;
}

void BookingManager::printAllReservations() const {
    cout << "--- All Reservations ---" << endl;
    for (size_t i = 0; i < reservations.size(); ++i) {
        cout << reservations[i].toString() << endl;
    }
    cout << "------------------------" << endl;
}

size_t BookingManager::getReservationCount() const {
    return reservations.size();
}