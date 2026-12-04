#include <gtest/gtest.h>
#include "ServiceManager.h"

TEST(ServiceManagerTest, AddCompleteAndMissing) {
    ServiceManager sm;
    ServiceOrder order(Id(1), Id(2), 2, Money(300, Currency::RUB));
    sm.addOrder(order);
    EXPECT_EQ(sm.getOrderCount(), 1u);

    sm.completeOrder(order.getId());
    EXPECT_TRUE(sm.findOrderById(order.getId())->isCompleted());
    EXPECT_THROW(sm.findOrderById(Id(99999)), ServiceNotAvailableException);
}