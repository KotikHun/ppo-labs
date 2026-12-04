#pragma once

#include "Room.h"
#include "RoomNotFoundException.h"
#include <iostream>
#include <memory>
#include <vector>

/**
 * @brief Manages all rooms in the hotel.
 */
class RoomManager {
private:
    std::vector<std::unique_ptr<Room>> rooms;

public:
    RoomManager();
    RoomManager(const RoomManager&) = delete;
    RoomManager& operator=(const RoomManager&) = delete;
    ~RoomManager();

    void addRoom(Room* room);
    Room* findRoomById(const Id& id);
    Room* findRoomByNumber(int number);

    void changeRoomStatus(const Id& id, RoomStatus newStatus);
    size_t getAvailableRoomCount() const;
    void printAvailableRooms() const;
    void printAllRooms() const;

    size_t getRoomCount() const;
};