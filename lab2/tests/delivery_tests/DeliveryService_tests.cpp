#include <gtest/gtest.h>

#include <memory>

import lab2.delivery.DeliveryService;
import lab2.warehouse.Reservation;
import lab2.delivery.Vehicle;
import lab2.common.Quantity;
import lab2.delivery.Route;
import lab2.errors.Errors;
import lab2.test_data;

using lab2::delivery::RefrigeratedTruck;
using lab2::delivery::DeliveryService;
using lab2::delivery::Vehicle;
using lab2::delivery::Route;
using lab2::delivery::Van;

using lab2::warehouse::Reservation;
using lab2::common::Quantity;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(DeliveryServiceTest, PicksVehicleByConditions)
{
    const auto      otc  = test::make_otc();
    const auto      cold = test::make_cold();
    DeliveryService delivery;
    delivery.add_vehicle(std::make_unique<Van>("VAN", Quantity(10), false));
    delivery.add_vehicle(std::make_unique<RefrigeratedTruck>("TRUCK", Quantity(20), 5));

    EXPECT_EQ(delivery.vehicles().size(), 2U);
    EXPECT_EQ(delivery.pick_vehicle({ otc.get() },  Quantity(10)).plate_number(), "VAN");
    EXPECT_EQ(delivery.pick_vehicle({ cold.get() }, Quantity(10)).plate_number(), "TRUCK");
    EXPECT_EQ(delivery.pick_vehicle({ otc.get() },  Quantity(15)).plate_number(), "TRUCK");
}

TEST(DeliveryServiceTest, ExplainsWhyThereIsNoVehicle)
{
    const auto      otc  = test::make_otc();
    const auto      cold = test::make_cold();
    DeliveryService delivery;
    delivery.add_vehicle(std::make_unique<Van>("VAN", Quantity(10), false));

    EXPECT_THROW(static_cast<void>(delivery.pick_vehicle({ otc.get() },  Quantity(11))), errors::CapacityError);
    EXPECT_THROW(static_cast<void>(delivery.pick_vehicle({ cold.get() }, Quantity(1))),  errors::StorageConditionError);
}

TEST(DeliveryServiceTest, RejectsDuplicateAndEmptyVehicle)
{
    DeliveryService delivery;
    delivery.add_vehicle(std::make_unique<Van>("VAN", Quantity(10), false));

    EXPECT_THROW(delivery.add_vehicle(std::make_unique<Van>("VAN", Quantity(10), false)), errors::DuplicateError);
    EXPECT_THROW(delivery.add_vehicle(nullptr), errors::InvalidValueError);
}

TEST(DeliveryServiceTest, BusyVehicleIsNotPickedUntilDelivery)
{
    const auto      drug   = test::make_otc();
    const auto      driver = test::make_driver();
    const Route     route(test::address(), test::address(), 10);
    DeliveryService delivery;
    delivery.add_vehicle(std::make_unique<Van>("VAN", Quantity(10), false));

    Vehicle& vehicle = delivery.pick_vehicle({ drug.get() }, Quantity(3));
    delivery.dispatch("ЗК-1", route, { Reservation("ЗК-1", "B-1", Quantity(3)) }, vehicle, *driver, test::today());

    EXPECT_THROW(static_cast<void>(delivery.pick_vehicle({ drug.get() }, Quantity(1))), errors::StorageConditionError);
    EXPECT_EQ(delivery.find_shipment("ЗК-1").vehicle_plate(), "VAN");
    EXPECT_EQ(delivery.packs_shipped_from("B-1"), Quantity(3));
    EXPECT_EQ(delivery.shipments().size(), 1U);

    delivery.complete("ЗК-1", *driver);
    EXPECT_NO_THROW(static_cast<void>(delivery.pick_vehicle({ drug.get() }, Quantity(1))));
}

TEST(DeliveryServiceTest, RejectsUnknownOrder)
{
    const auto      driver = test::make_driver();
    DeliveryService delivery;

    EXPECT_THROW(static_cast<void>(delivery.find_shipment("ЗК-1")), errors::NotFoundError);
    EXPECT_THROW(delivery.complete("ЗК-1", *driver),                errors::NotFoundError);
}

TEST(DeliveryServiceTest, RejectsVehicleFromOutside)
{
    const auto      driver = test::make_driver();
    const Route     route(test::address(), test::address(), 10);
    Van             foreign_van("ЧУЖАЯ", Quantity(10), false);
    DeliveryService delivery;

    delivery.dispatch("ЗК-1", route, { Reservation("ЗК-1", "B-1", Quantity(3)) }, foreign_van, *driver, test::today());

    EXPECT_THROW(delivery.complete("ЗК-1", *driver), errors::NotFoundError);
}

TEST(DeliveryServiceTest, ServicesOnlyVehiclesThatNeedIt)
{
    DeliveryService delivery;
    delivery.add_vehicle(std::make_unique<Van>("VAN-1", Quantity(10), false));
    delivery.add_vehicle(std::make_unique<Van>("VAN-2", Quantity(10), false));

    delivery.vehicles().front()->start_trip();
    delivery.vehicles().front()->finish_trip(Vehicle::SERVICE_INTERVAL_KM);

    EXPECT_EQ(delivery.service_vehicles(), 1);
    EXPECT_EQ(delivery.service_vehicles(), 0);
}
