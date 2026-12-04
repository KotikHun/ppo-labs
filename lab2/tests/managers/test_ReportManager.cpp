#include <gtest/gtest.h>
#include "ReportManager.h"
#include "StandardRoom.h"

TEST(ReportManagerTest, SummaryAndFreeRoomsReport) {
    GuestManager gm;
    RoomManager rm;
    BookingManager bm;
    PaymentManager pm;
    ReportManager rep;

    rm.addRoom(new StandardRoom(101, 2, RoomStatus::Available, Money(100, Currency::RUB), true));
    EXPECT_NO_THROW(rep.printSummaryReport(gm, rm, bm, pm));
    EXPECT_NO_THROW(rep.printFreeRoomsReport(rm));
}