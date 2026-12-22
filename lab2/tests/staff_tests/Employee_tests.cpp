#include <gtest/gtest.h>

import lab2.staff.Employee;
import lab2.errors.Errors;
import lab2.common.Money;
import lab2.test_data;

using lab2::staff::Storekeeper;
using lab2::staff::Driver;

using lab2::common::Money;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(EmployeeTest, RejectsEmptyIdAndZeroSalary)
{
    EXPECT_THROW(Storekeeper("", "Имя", test::today(), Money(1)),   errors::InvalidValueError);
    EXPECT_THROW(Storekeeper("K-1", "Имя", test::today(), Money()), errors::InvalidValueError);
}

TEST(EmployeeTest, ExperienceCountsFullYears)
{
    const auto employee = test::make_storekeeper();

    EXPECT_EQ(employee->experience_years(test::today()), 2);
    EXPECT_THROW(static_cast<void>(employee->experience_years(test::today().plus_days(-900))), errors::InvalidValueError);
}

TEST(EmployeeTest, RaiseSalaryByPercent)
{
    const auto employee = test::make_storekeeper();

    employee->raise_salary(10);

    EXPECT_EQ(employee->salary(), Money::from_rubles(1100));
    EXPECT_THROW(employee->raise_salary(0), errors::InvalidValueError);
}

TEST(ManagerTest, BonusIsPercentOfSales)
{
    const auto manager = test::make_manager();

    manager->register_sale(Money::from_rubles(500));

    EXPECT_EQ(manager->position(), "менеджер");
    EXPECT_EQ(manager->bonus(),  Money::from_rubles(50));
    EXPECT_EQ(manager->salary(), Money::from_rubles(1050));

    manager->start_new_month();
    EXPECT_EQ(manager->bonus(), Money());
    EXPECT_THROW(manager->register_sale(Money()), errors::InvalidValueError);
}

TEST(ManagerTest, ServesOnlyAssignedClients)
{
    const auto manager = test::make_manager();
    const auto client  = test::make_pharmacy("A");

    EXPECT_FALSE(manager->serves(*client));

    manager->assign_client(*client);

    EXPECT_TRUE(manager->serves(*client));
    EXPECT_THROW(manager->assign_client(*client), errors::DuplicateError);
}

TEST(StorekeeperTest, BonusForEveryPickedOrder)
{
    const auto storekeeper = test::make_storekeeper();

    storekeeper->register_picking();
    storekeeper->register_picking();

    EXPECT_EQ(storekeeper->position(), "кладовщик");
    EXPECT_EQ(storekeeper->bonus(), Money::from_rubles(10));

    storekeeper->start_new_month();
    EXPECT_EQ(storekeeper->bonus(), Money());
}

TEST(StorekeeperTest, SafeAccessIsGrantedAndRevoked)
{
    const auto storekeeper = test::make_storekeeper();
    EXPECT_FALSE(storekeeper->has_safe_access());

    storekeeper->grant_safe_access();
    EXPECT_TRUE(storekeeper->has_safe_access());

    storekeeper->revoke_safe_access();
    EXPECT_FALSE(storekeeper->has_safe_access());
}

TEST(DriverTest, BonusForKilometers)
{
    const auto driver = test::make_driver();

    driver->start_trip(test::today(), 2);
    driver->finish_trip(100);

    EXPECT_EQ(driver->position(), "водитель");
    EXPECT_EQ(driver->bonus(), Money::from_rubles(20));

    driver->start_new_month();
    EXPECT_EQ(driver->bonus(), Money());
}

TEST(DriverTest, CannotDriveTwiceOrLeaveDuringTrip)
{
    const auto driver = test::make_driver();
    EXPECT_NO_THROW(driver->ensure_can_leave());

    driver->start_trip(test::today(), 2);

    EXPECT_THROW(driver->start_trip(test::today(), 2), errors::InvalidStateError);
    EXPECT_THROW(driver->ensure_can_leave(),           errors::InvalidStateError);
}

TEST(DriverTest, RejectsLongTripAndExpiredLicense)
{
    const auto driver = test::make_driver();

    EXPECT_THROW(driver->ensure_can_drive(test::today(), Driver::MAX_TRIP_HOURS + 1), errors::InvalidValueError);
    EXPECT_THROW(driver->ensure_can_drive(test::today().plus_days(test::LONG_LIFE_DAYS + 1), 1), errors::LicenseError);
    EXPECT_THROW(driver->finish_trip(10), errors::InvalidStateError);
}
