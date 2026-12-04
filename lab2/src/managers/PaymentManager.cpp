#include "PaymentManager.h"
#include "CardPayment.h"
#include "CashPayment.h"
#include "OnlinePayment.h"
#include <string>

using namespace std;

namespace {

const char* paymentStatusToRu(PaymentStatus status) {
    switch (status) {
    case PaymentStatus::Pending: return "Ожидает";
    case PaymentStatus::Success: return "Успешно";
    case PaymentStatus::Failed: return "Отклонён";
    case PaymentStatus::Refunded: return "Возврат";
    }
    return "Неизвестно";
}

string paymentMethodToRu(const Payment& payment) {
    if (const auto* cash = dynamic_cast<const CashPayment*>(&payment)) {
        return "Наличные (сдача: " + cash->getChangeGiven().toString() + ")";
    }
    if (dynamic_cast<const CardPayment*>(&payment) != nullptr) {
        return "Банковская карта";
    }
    if (const auto* online = dynamic_cast<const OnlinePayment*>(&payment)) {
        return "Онлайн (" + online->getEmail() + ")";
    }
    return "Платёж";
}

} // namespace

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
    throw InvalidPaymentException("Платёж не найден.");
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
    cout << "\n--- Журнал платежей (" << payments.size() << ") ---\n";
    if (payments.empty()) {
        cout << "  Платежей пока нет.\n";
    }
    for (const auto& payment : payments) {
        cout << "  [" << payment->getId().toString() << "] "
             << paymentMethodToRu(*payment)
             << " | Сумма: " << payment->getAmount().toString()
             << " | Дата: " << payment->getPaymentDate().toString()
             << " | Статус: " << paymentStatusToRu(payment->getStatus());
        if (!payment->getTransactionCode().empty() && payment->getTransactionCode() != "TXN-000") {
            cout << " | Назначение: " << payment->getTransactionCode();
        }
        cout << "\n";
    }
    cout << "-----------------------------------\n";
}

size_t PaymentManager::getPaymentCount() const {
    return payments.size();
}
