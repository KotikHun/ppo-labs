#include <gtest/gtest.h>
#include "RoomManager.h"
#include "StandardRoom.h"
#include "LuxRoom.h"

TEST(RoomManagerTest, ManageAndFilterAvailableRooms) {
    RoomManager rm;
    auto* r1 = new StandardRoom(101, 2, RoomStatus::Available, Money(100, Currency::RUB), true);
    auto* r2 = new LuxRoom(201, 3, RoomStatus::Occupied, Money(250, Currency::RUB), true);
    rm.addRoom(r1);
    rm.addRoom(r2);

    EXPECT_EQ(rm.getRoomCount(), 2u);
    EXPECT_EQ(rm.getAvailableRoomCount(), 1u);
    EXPECT_EQ(rm.findRoomByNumber(101)->getId(), r1->getId());

    rm.changeRoomStatus(r1->getId(), RoomStatus::Occupied);
    EXPECT_EQ(rm.getAvailableRoomCount(), 0u);
    rm.printAvailableRooms();
    EXPECT_THROW(rm.findRoomById(Id(9999)), RoomNotFoundException);
}