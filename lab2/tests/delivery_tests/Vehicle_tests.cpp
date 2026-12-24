#include <gtest/gtest.h>

import lab2.delivery.Vehicle;
import lab2.common.Quantity;
import lab2.delivery.Route;
import lab2.errors.Errors;
import lab2.common.Money;
import lab2.test_data;

using lab2::delivery::RefrigeratedTruck;
using lab2::delivery::Vehicle;
using lab2::delivery::Route;
using lab2::delivery::Van;

using lab2::common::Quantity;
using lab2::common::Money;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(VehicleTest, RejectsEmptyPlateAndZeroCapacity)
{
    EXPECT_THROW(Van("", Quantity(10), false),    errors::InvalidValueError);
    EXPECT_THROW(Van("VAN", Quantity(), false),   errors::InvalidValueError);
}

TEST(VehicleTest, TripStartsAndFinishesInTurn)
{
    Van van("VAN", Quantity(10), false);

    EXPECT_THROW(van.finish_trip(10), errors::InvalidStateError);

    van.start_trip();
    EXPECT_TRUE(van.is_on_trip());
    EXPECT_THROW(van.start_trip(), errors::InvalidStateError);

    van.finish_trip(10);
    EXPECT_FALSE(van.is_on_trip());
}

TEST(VehicleTest, NeedsServiceAfterInterval)
{
    Van van("VAN", Quantity(10), false);
    van.start_trip();
    van.finish_trip(Vehicle::SERVICE_INTERVAL_KM);

    EXPECT_TRUE(van.needs_service());
    EXPECT_THROW(van.start_trip(), errors::InvalidStateError);

    van.complete_service();
    EXPECT_NO_THROW(van.start_trip());
}

TEST(VehicleTest, RefrigeratedTripCostsMore)
{
    const Route             route(test::address(), test::address(), 100);
    const Van               van("VAN", Quantity(10), false);
    const RefrigeratedTruck truck("TRUCK", Quantity(10), 5);

    EXPECT_EQ(van.trip_cost(route),   Money::from_rubles(60));
    EXPECT_EQ(truck.trip_cost(route), Money::from_rubles(95));
}

TEST(VanTest, CarriesControlledOnlyWithSafeBox)
{
    const auto otc        = test::make_otc();
    const auto cold       = test::make_cold();
    const auto controlled = test::make_controlled();
    const Van  plain  ("VAN-1", Quantity(10), false);
    const Van  secured("VAN-2", Quantity(10), true);

    EXPECT_TRUE(plain.can_carry(*otc));
    EXPECT_FALSE(plain.can_carry(*cold));
    EXPECT_FALSE(plain.can_carry(*controlled));
    EXPECT_TRUE(secured.can_carry(*controlled));

    EXPECT_TRUE(secured.can_carry_all({ otc.get(), controlled.get() }));
    EXPECT_FALSE(secured.can_carry_all({ otc.get(), cold.get() }));
}

TEST(VanTest, FitsUpToCapacity)
{
    const Van van("VAN", Quantity(10), false);

    EXPECT_TRUE(van.can_fit(Quantity(10)));
    EXPECT_FALSE(van.can_fit(Quantity(11)));
}

TEST(RefrigeratedTruckTest, CarriesColdOnlyWhileItIsCold)
{
    const auto        otc        = test::make_otc();
    const auto        cold       = test::make_cold();
    const auto        controlled = test::make_controlled();
    RefrigeratedTruck truck("TRUCK", Quantity(10), 5);

    EXPECT_TRUE(truck.can_carry(*cold));
    EXPECT_TRUE(truck.can_carry(*otc));
    EXPECT_FALSE(truck.can_carry(*controlled));

    truck.set_cabin_temperature(12);
    EXPECT_FALSE(truck.can_carry(*cold));
}

TEST(RefrigeratedTruckTest, BrokenCoolingBlocksColdCargo)
{
    const auto        cold = test::make_cold();
    RefrigeratedTruck truck("TRUCK", Quantity(10), 5);

    truck.report_cooling_fault();
    EXPECT_FALSE(truck.can_carry(*cold));
    EXPECT_THROW(truck.set_cabin_temperature(4), errors::InvalidStateError);

    truck.repair_cooling();
    EXPECT_TRUE(truck.can_carry(*cold));
}
