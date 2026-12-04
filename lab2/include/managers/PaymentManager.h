#pragma once

#include "Payment.h"
#include "InvalidPaymentException.h"
#include <iostream>
#include <memory>
#include <vector>

/** @brief Manages payments. */
class PaymentManager {
private:
    std::vector<std::unique_ptr<Payment>> payments;

public:
    PaymentManager();
    PaymentManager(const PaymentManager&) = delete;
    PaymentManager& operator=(const PaymentManager&) = delete;
    ~PaymentManager();

    void addPayment(Payment* payment);
    Payment* findPaymentById(const Id& id);
    void processPayment(const Id& id);
    size_t countCompletedPayments() const;

    void printAllPayments() const;
    size_t getPaymentCount() const;
};