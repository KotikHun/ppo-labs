#include <gtest/gtest.h>
#include "StaffManager.h"
#include "Administrator.h"
#include "Chef.h"

TEST(StaffManagerTest, PayrollAndRemoval) {
    StaffManager sm;
    auto* admin = new Administrator("Anna", "Ivanova", Date(10, 5, 1992),
                                    ContactInfo("+375291111111", "a@h.by"), Gender::Female,
                                    "Admin", 1500.0, 2);
    auto* chef = new Chef("Petr", "Sidorov", Date(3, 8, 1988),
                          ContactInfo("+375292222222", "p@h.by"), Gender::Male,
                          "Chef", 2500.0, "Italian");
    sm.addEmployee(admin);
    sm.addEmployee(chef);

    EXPECT_EQ(sm.getEmployeeCount(), 2u);
    EXPECT_DOUBLE_EQ(sm.calculateTotalPayroll(), 4000.0);
    EXPECT_NE(admin->toString().find("Anna Ivanova"), std::string::npos);

    sm.removeEmployee(admin->getId());
    EXPECT_EQ(sm.getEmployeeCount(), 1u);
    EXPECT_THROW(sm.removeEmployee(Id(99999)), GuestNotFoundException);
}