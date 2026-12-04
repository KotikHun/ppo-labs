#include "PaymentManager.h"

using namespace std;

PaymentManager::PaymentManager() = default;
PaymentManager::~PaymentManager() = default;

void PaymentManager::addPayment(Payment* payment) {
    if (payment != nullptr) {
        payments.emplace_back(payment);
    }
}

Payment* PaymentManager::findPaymentById(const Id& id) {
    for (const auto& payment : payments) {
        if (payment->getId() == id) {
            return payment.get();
        }
    }
    throw InvalidPaymentException("Payment not found.");
}

void PaymentManager::processPayment(const Id& id) {
    Payment* p = findPaymentById(id);
    p->processPayment();
}

size_t PaymentManager::countCompletedPayments() const {
    size_t count = 0;
    for (const auto& payment : payments) {
        if (payment->getStatus() == PaymentStatus::Success) {
            count++;
        }
    }
    return count;
}

void PaymentManager::printAllPayments() const {
    cout << "--- All Payments ---" << endl;
    for (const auto& payment : payments) {
        cout << payment->toString() << endl;
    }
}

size_t PaymentManager::getPaymentCount() const {
    return payments.size();
}