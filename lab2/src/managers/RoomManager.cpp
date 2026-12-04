#include "RoomManager.h"

using namespace std;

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
    throw RoomNotFoundException("Room with this ID was not found.");
}

Room* RoomManager::findRoomByNumber(int number) {
    for (const auto& room : rooms) {
        if (room->getRoomNumber() == number) {
            return room.get();
        }
    }
    throw RoomNotFoundException("Room with this number was not found.");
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
    cout << "--- Available Rooms ---" << endl;
    for (const auto& room : rooms) {
        if (room->getStatus() == RoomStatus::Available) {
            cout << room->toString() << endl;
        }
    }
    cout << "-----------------------" << endl;
}

void RoomManager::printAllRooms() const {
    cout << "--- All Rooms ---" << endl;
    for (const auto& room : rooms) {
        cout << room->toString() << endl;
    }
    cout << "-----------------" << endl;
}

size_t RoomManager::getRoomCount() const {
    return rooms.size();
}