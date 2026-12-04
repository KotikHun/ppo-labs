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
    throw GuestNotFoundException("Employee not found.");
}

void StaffManager::removeEmployee(const Id& id) {
    for (size_t i = 0; i < employees.size(); ++i) {
        if (employees[i]->getId() == id) {
            employees.erase(employees.begin() + i);
            return;
        }
    }
    throw GuestNotFoundException("Employee not found.");
}

double StaffManager::calculateTotalPayroll() const {
    double total = 0.0;
    for (const auto& emp : employees) {
        total += emp->getSalary();
    }
    return total;
}

void StaffManager::printAllEmployees() const {
    cout << "--- All Employees ---" << endl;
    for (const auto& emp : employees) {
        cout << emp->toString() << endl;
    }
}

size_t StaffManager::getEmployeeCount() const {
    return employees.size();
}