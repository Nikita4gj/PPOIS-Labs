#include <gtest/gtest.h>

#include <utility>
#include <memory>

import lab2.staff.StaffRegistry;
import lab2.staff.Employee;
import lab2.errors.Errors;
import lab2.test_data;

using lab2::staff::StaffRegistry;
using lab2::staff::Storekeeper;
using lab2::staff::Manager;
using lab2::staff::Driver;

namespace errors = lab2::errors;
namespace test   = lab2::test;

namespace {
    StaffRegistry full_registry()
    {
        StaffRegistry registry;
        registry.hire(test::make_manager("M-1"));
        registry.hire(test::make_storekeeper("K-1"));
        registry.hire(test::make_driver("V-1"));

        return registry;
    }
}

TEST(StaffRegistryTest, FindsByIdAndPosition)
{
    const StaffRegistry registry = full_registry();

    EXPECT_EQ(registry.all().size(), 3U);
    EXPECT_EQ(registry.find("M-1").position(), "менеджер");
    EXPECT_EQ(registry.find_storekeeper("K-1").id(), "K-1");
    EXPECT_EQ(registry.find_driver("V-1").id(), "V-1");
}

TEST(StaffRegistryTest, RejectsUnknownOrWrongPosition)
{
    const StaffRegistry registry = full_registry();

    EXPECT_THROW(static_cast<void>(registry.find("X")),               errors::NotFoundError);
    EXPECT_THROW(static_cast<void>(registry.find_storekeeper("V-1")), errors::NotFoundError);
    EXPECT_THROW(static_cast<void>(registry.find_driver("K-1")),      errors::NotFoundError);
}

//* Номер занят, даже если под ним работает сотрудник другой должности
TEST(StaffRegistryTest, RejectsBusyIdAndEmptyEmployee)
{
    StaffRegistry registry = full_registry();

    EXPECT_THROW(registry.hire(test::make_driver("K-1")),       errors::DuplicateError);
    EXPECT_THROW(registry.hire(std::unique_ptr<Manager>()),     errors::InvalidValueError);
    EXPECT_THROW(registry.hire(std::unique_ptr<Storekeeper>()), errors::InvalidValueError);
    EXPECT_THROW(registry.hire(std::unique_ptr<Driver>()),      errors::InvalidValueError);
}

TEST(StaffRegistryTest, FireRemovesEmployee)
{
    StaffRegistry registry = full_registry();

    registry.fire("K-1");

    EXPECT_EQ(registry.all().size(), 2U);
    EXPECT_THROW(registry.fire("K-1"), errors::NotFoundError);
}

TEST(StaffRegistryTest, FireAcceptsIdOfEmployeeItself)
{
    StaffRegistry registry = full_registry();

    registry.fire(registry.find("V-1").id());

    EXPECT_THROW(static_cast<void>(registry.find("V-1")), errors::NotFoundError);
    EXPECT_EQ(registry.all().size(), 2U);
}

TEST(StaffRegistryTest, DriverOnTripCannotBeFired)
{
    StaffRegistry registry = full_registry();
    registry.find_driver("V-1").start_trip(test::today(), 1);

    EXPECT_THROW(registry.fire("V-1"), errors::InvalidStateError);
    EXPECT_EQ(registry.all().size(), 3U);
}

TEST(StaffRegistryTest, FindsManagerOfClient)
{
    const auto client = test::make_pharmacy("A");
    auto       manager = test::make_manager("M-1");
    manager->assign_client(*client);

    StaffRegistry registry;
    registry.hire(std::move(manager));

    ASSERT_NE(registry.find_manager_of(*client), nullptr);
    EXPECT_EQ(registry.find_manager_of(*client)->id(), "M-1");
    EXPECT_EQ(registry.find_manager_of(*test::make_pharmacy("B")), nullptr);
}
