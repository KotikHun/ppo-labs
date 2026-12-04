#include <gtest/gtest.h>
#include "BookingManager.h"
#include "InvalidDateException.h"

TEST(BookingManagerTest, BasicInstantiation) {
    BookingManager bm;
    EXPECT_EQ(bm.getReservationCount(), 0u);
    EXPECT_THROW(
        bm.makeReservation(Id(1), Id(1), Date(10, 5, 2026), Date(5, 5, 2026), Money(100, Currency::RUB)),
        InvalidDateException
    );
}