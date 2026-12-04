#include <gtest/gtest.h>
#include <memory>
#include "GuestManager.h"
#include "VipGuest.h"
#include "CorporateGuest.h"

TEST(GuestManagerTest, PolymorphicStorageWithoutSlicing) {
    GuestManager gm;
    auto vip = std::make_unique<VipGuest>(
        "Elena", "Romanova", Date(12, 4, 1995),
        ContactInfo("+375291112233", "elena@vip.com"), Gender::Female, "KB1234", 15);
    Id vipId = vip->getId();
    gm.addGuest(std::move(vip));
    gm.addGuest(std::make_unique<CorporateGuest>(
        "Ivan", "Petrov", Date(1, 1, 1990),
        ContactInfo("+375290001122", "ivan@corp.com"), Gender::Male, "MP999", "Acme"));

    EXPECT_EQ(gm.getGuestCount(), 2u);
    EXPECT_TRUE(gm.hasGuest(vipId));
    EXPECT_EQ(gm.countVipGuests(), 1u);

    Guest* found = gm.findGuestById(vipId);
    auto* foundVip = dynamic_cast<VipGuest*>(found);
    ASSERT_NE(foundVip, nullptr);
    EXPECT_EQ(foundVip->getDiscountPercent(), 15);
    EXPECT_EQ(foundVip->getFullName(), "Elena Romanova");
}

TEST(GuestManagerTest, RemoveAndNotFound) {
    GuestManager gm;
    Guest g("Test", "User", Date(), ContactInfo(), Gender::Other, "P1");
    gm.addGuest(g);
    gm.removeGuest(g.getId());
    EXPECT_FALSE(gm.hasGuest(g.getId()));
    EXPECT_THROW(gm.removeGuest(g.getId()), GuestNotFoundException);
}