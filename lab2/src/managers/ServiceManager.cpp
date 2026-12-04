#include "ServiceManager.h"

using namespace std;

namespace {

const char* serviceStatusToRu(ServiceStatus status) {
    switch (status) {
    case ServiceStatus::Ordered: return "Заказана";
    case ServiceStatus::Completed: return "Выполнена";
    case ServiceStatus::Cancelled: return "Отменена";
    }
    return "Неизвестно";
}

} // namespace

ServiceManager::ServiceManager() = default;
ServiceManager::~ServiceManager() = default;

void ServiceManager::addOrder(const ServiceOrder& order) {
    orders.push_back(order);
}

ServiceOrder* ServiceManager::findOrderById(const Id& id) {
    for (auto& order : orders) {
        if (order.getId() == id) {
            return &order;
        }
    }
    throw ServiceNotAvailableException("Заказ услуги не найден.");
}

void ServiceManager::completeOrder(const Id& id) {
    ServiceOrder* order = findOrderById(id);
    order->setStatus(ServiceStatus::Completed);
}

void ServiceManager::printAllOrders() const {
    cout << "\n--- Заказы услуг (" << orders.size() << ") ---\n";
    for (const auto& order : orders) {
        cout << "  [" << order.getId().toString() << "] Гость: " << order.getGuestId().toString()
             << " | Услуга: " << order.getServiceId().toString()
             << " | Кол-во: " << order.getQuantity()
             << " | Сумма: " << order.getTotalCost().toString()
             << " | Статус: " << serviceStatusToRu(order.getStatus()) << "\n";
    }
    cout << "--------------------------------\n";
}

size_t ServiceManager::getOrderCount() const {
    return orders.size();
}

const std::vector<ServiceOrder>& ServiceManager::getOrders() const {
    return orders;
}
