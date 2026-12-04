#include "RoomManager.h"
#include "Apartment.h"
#include "LuxRoom.h"
#include "StandardRoom.h"
#include "SuiteRoom.h"
#include <string>

using namespace std;

namespace {

const char* statusToRu(RoomStatus status) {
    switch (status) {
    case RoomStatus::Available: return "Свободен";
    case RoomStatus::Occupied: return "Занят";
    case RoomStatus::Cleaning: return "На уборке";
    case RoomStatus::Maintenance: return "На ремонте";
    }
    return "Неизвестно";
}

string describeRoomType(const Room& room) {
    if (const auto* stdRoom = dynamic_cast<const StandardRoom*>(&room)) {
        return string("Стандарт (балкон: ") + (stdRoom->getHasBalcony() ? "да)" : "нет)");
    }
    if (const auto* lux = dynamic_cast<const LuxRoom*>(&room)) {
        return string("Люкс (джакузи: ") + (lux->getHasJacuzzi() ? "да)" : "нет)");
    }
    if (const auto* suite = dynamic_cast<const SuiteRoom*>(&room)) {
        return string("Сьют (бассейн/терраса: ") + (suite->getHasPrivatePool() ? "да)" : "нет)");
    }
    if (const auto* apt = dynamic_cast<const Apartment*>(&room)) {
        return "Апартаменты (комнат: " + to_string(apt->getRoomCount()) + ")";
    }
    return "Номер";
}

void printRoomRow(const Room& room) {
    cout << "  [" << room.getId().toString() << "] №" << room.getRoomNumber()
         << " | " << describeRoomType(room)
         << " | Мест: " << room.getCapacity()
         << " | Цена: " << room.getBasePrice().toString()
         << " | Статус: " << statusToRu(room.getStatus()) << "\n";
}

} // namespace

RoomManager::RoomManager() = default;
RoomManager::~RoomManager() = default;

void RoomManager::addRoom(Room* room) {
    if (room != nullptr) {
        rooms.emplace_back(room);
    }
}

Room* RoomManager::findRoomById(const Id& id) {
    for (const auto& room : rooms) {
        if (room->getId() == id) {
            return room.get();
        }
    }
    throw RoomNotFoundException("Номер с указанным ID не найден.");
}

Room* RoomManager::findRoomByNumber(int number) {
    for (const auto& room : rooms) {
        if (room->getRoomNumber() == number) {
            return room.get();
        }
    }
    throw RoomNotFoundException("Номер с таким номером комнаты не найден.");
}

void RoomManager::changeRoomStatus(const Id& id, RoomStatus newStatus) {
    Room* room = findRoomById(id);
    room->setStatus(newStatus);
}

size_t RoomManager::getAvailableRoomCount() const {
    size_t count = 0;
    for (const auto& room : rooms) {
        if (room->getStatus() == RoomStatus::Available) {
            count++;
        }
    }
    return count;
}

void RoomManager::printAvailableRooms() const {
    cout << "--- Свободные номера ---\n";
    bool any = false;
    for (const auto& room : rooms) {
        if (room->getStatus() == RoomStatus::Available) {
            printRoomRow(*room);
            any = true;
        }
    }
    if (!any) {
        cout << "  Свободных номеров нет.\n";
    }
    cout << "------------------------\n";
}

void RoomManager::printAllRooms() const {
    cout << "\n--- Номерной фонд (" << rooms.size() << ") ---\n";
    if (rooms.empty()) {
        cout << "  Номерной фонд пуст.\n";
    } else {
        for (const auto& room : rooms) {
            printRoomRow(*room);
        }
    }
    cout << "------------------------------\n";
}

size_t RoomManager::getRoomCount() const {
    return rooms.size();
}
