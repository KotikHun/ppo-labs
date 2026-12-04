#include <gtest/gtest.h>
#include "PaymentManager.h"
#include "CashPayment.h"
#include "CardPayment.h"

TEST(PaymentManagerTest, ProcessAndCountCompleted) {
    PaymentManager pm;
    auto* cash = new CashPayment(Money(100, Currency::RUB), Date(1, 5, 2026), Money(120, Currency::RUB));
    auto* badCard = new CardPayment(Money(200, Currency::RUB), Date(1, 5, 2026), "");
    pm.addPayment(cash);
    pm.addPayment(badCard);

    pm.processPayment(cash->getId());
    pm.processPayment(badCard->getId());
    EXPECT_EQ(pm.getPaymentCount(), 2u);
    EXPECT_EQ(pm.countCompletedPayments(), 1u);
    EXPECT_THROW(pm.findPaymentById(Id(99999)), InvalidPaymentException);
}