#include <gtest/gtest.h>
#include "Hotel.h"
#include "StandardRoom.h"

TEST(HotelTest, FacadePropertiesAndManagers) {
    Hotel hotel;
    hotel.setHotelName("Grand Palace");
    hotel.setStarRating(5);
    hotel.setContactPhone("+375291112233");
    hotel.setContactEmail("info@grand.by");

    EXPECT_EQ(hotel.getHotelName(), "Grand Palace");
    EXPECT_EQ(hotel.getStarRating(), 5);
    EXPECT_EQ(hotel.getContactPhone(), "+375291112233");
    EXPECT_EQ(hotel.getContactEmail(), "info@grand.by");

    hotel.log("Test facade log");
    hotel.getRoomManager().addRoom(new StandardRoom(105, 2, RoomStatus::Available, Money(200, Currency::RUB), false));
    EXPECT_EQ(hotel.getRoomManager().getRoomCount(), 1u);
}