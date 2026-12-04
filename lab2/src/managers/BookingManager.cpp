#include "BookingManager.h"
#include "InvalidDateException.h"

using namespace std;

namespace {

const char* bookingStatusToRu(BookingStatus status) {
    switch (status) {
    case BookingStatus::Pending: return "Ожидает";
    case BookingStatus::Confirmed: return "Подтверждена";
    case BookingStatus::Cancelled: return "Отменена";
    case BookingStatus::Completed: return "Завершена";
    }
    return "Неизвестно";
}

} // namespace

BookingManager::BookingManager() = default;
BookingManager::~BookingManager() = default;

void BookingManager::makeReservation(const Id& guestId, const Id& roomId,
                                     const Date& startDate, const Date& endDate,
                                     const Money& totalAmount) {
    if (!startDate.isValid() || !endDate.isValid() || startDate > endDate) {
        throw InvalidDateException("Некорректный диапазон дат бронирования.");
    }
    for (const auto& res : reservations) {
        if (res.getRoomId() != roomId || res.getStatus() == BookingStatus::Cancelled) {
            continue;
        }
        if (startDate <= res.getEndDate() && endDate >= res.getStartDate()) {
            throw RoomAlreadyBookedException("Номер уже забронирован на выбранные даты.");
        }
    }
    reservations.emplace_back(guestId, roomId, startDate, endDate, totalAmount);
}

Reservation* BookingManager::findReservationById(const Id& id) {
    for (auto& res : reservations) {
        if (res.getId() == id) {
            return &res;
        }
    }
    throw ReservationNotFoundException("Бронирование не найдено.");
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
    cout << "\n--- Журнал бронирований (" << reservations.size() << ") ---\n";
    if (reservations.empty()) {
        cout << "  Бронирований пока нет.\n";
    } else {
        for (const auto& res : reservations) {
            cout << "  [" << res.getId().toString() << "] Гость: " << res.getGuestId().toString()
                 << " | Номер: " << res.getRoomId().toString()
                 << " | Даты: " << res.getStartDate().toString()
                 << " - " << res.getEndDate().toString()
                 << " | Сумма: " << res.getTotalAmount().toString()
                 << " | Статус: " << bookingStatusToRu(res.getStatus()) << "\n";
        }
    }
    cout << "-----------------------------------------\n";
}

size_t BookingManager::getReservationCount() const {
    return reservations.size();
}

const std::vector<Reservation>& BookingManager::getReservations() const {
    return reservations;
}
