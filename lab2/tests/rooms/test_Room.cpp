#include <gtest/gtest.h>
#include "StandardRoom.h"

TEST(RoomTest, AvailabilityOccupancyAndCapacity) {
    StandardRoom room(102, 2, RoomStatus::Available, Money(100, Currency::RUB), true);
    EXPECT_TRUE(room.isAvailable());
    EXPECT_TRUE(room.canAccommodate(2));
    EXPECT_FALSE(room.canAccommodate(0));
    EXPECT_FALSE(room.canAccommodate(3));

    room.occupy();
    EXPECT_FALSE(room.isAvailable());
    room.release();
    EXPECT_TRUE(room.isAvailable());
}