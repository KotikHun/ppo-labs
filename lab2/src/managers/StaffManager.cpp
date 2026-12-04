#include "StaffManager.h"

using namespace std;

StaffManager::StaffManager() = default;
StaffManager::~StaffManager() = default;

void StaffManager::addEmployee(Employee* emp) {
    if (emp != nullptr) {
        employees.emplace_back(emp);
    }
}

Employee* StaffManager::findEmployeeById(const Id& id) {
    for (const auto& emp : employees) {
        if (emp->getId() == id) {
            return emp.get();
        }
    }
    throw GuestNotFoundException("Сотрудник не найден.");
}

void StaffManager::removeEmployee(const Id& id) {
    for (size_t i = 0; i < employees.size(); ++i) {
        if (employees[i]->getId() == id) {
            employees.erase(employees.begin() + i);
            return;
        }
    }
    throw GuestNotFoundException("Сотрудник не найден.");
}

double StaffManager::calculateTotalPayroll() const {
    double total = 0.0;
    for (const auto& emp : employees) {
        total += emp->getSalary();
    }
    return total;
}

void StaffManager::printAllEmployees() const {
    cout << "\n--- Персонал отеля (" << employees.size() << ") ---\n";
    for (const auto& emp : employees) {
        cout << "  [" << emp->getId().toString() << "] Должность: " << emp->getPosition()
             << " | Отдел: " << emp->getDepartment()
             << " | Зарплата: " << emp->getSalary() << "\n";
    }
    cout << "---------------------------------\n";
}

size_t StaffManager::getEmployeeCount() const {
    return employees.size();
}
