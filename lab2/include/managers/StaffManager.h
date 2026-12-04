#pragma once

#include "Employee.h"
#include "GuestNotFoundException.h"
#include <iostream>
#include <memory>
#include <vector>

/** @brief Manages hotel employees. */
class StaffManager {
private:
    std::vector<std::unique_ptr<Employee>> employees;

public:
    StaffManager();
    StaffManager(const StaffManager&) = delete;
    StaffManager& operator=(const StaffManager&) = delete;
    ~StaffManager();

    void addEmployee(Employee* emp);
    Employee* findEmployeeById(const Id& id);
    void removeEmployee(const Id& id);
    double calculateTotalPayroll() const;

    void printAllEmployees() const;
    size_t getEmployeeCount() const;
};