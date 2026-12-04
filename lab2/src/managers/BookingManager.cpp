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

    // 1. Проверяем, не занят ли номер на эти даты
    for (size_t i = 0; i < reservations.size(); ++i) {
        // Если это тот же номер и статус не отменен
        if (reservations[i].getRoomId() == roomId && reservations[i].getStatus() != BookingStatus::Cancelled) {
            Date existingStart = reservations[i].getStartDate();
            Date existingEnd = reservations[i].getEndDate();

            // Проверка на пересечение интервалов
            bool isOverlap = (startDate <= existingEnd) && (endDate >= existingStart);
            
            if (isOverlap) {
                throw RoomAlreadyBookedException("Room is already booked for these dates.");
            }
        }
    }

    // 2. Если всё свободно, создаем бронь и добавляем в список
    Reservation newRes(guestId, roomId, startDate, endDate, totalAmount);
    reservations.push_back(newRes);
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