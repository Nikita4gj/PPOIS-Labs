#include <gtest/gtest.h>

import lab2.warehouse.Reservation;
import lab2.delivery.Shipment;
import lab2.delivery.Vehicle;
import lab2.common.Quantity;
import lab2.delivery.Route;
import lab2.errors.Errors;
import lab2.test_data;

using lab2::delivery::ShipmentStatus;
using lab2::delivery::Shipment;
using lab2::delivery::Route;
using lab2::delivery::Van;

using lab2::warehouse::Reservation;
using lab2::common::Quantity;

namespace errors = lab2::errors;
namespace test   = lab2::test;

namespace {
    Shipment make_shipment()
    {
        const Route route(test::address(), test::address("Брест"), 100);

        return Shipment("ОТГ-1", "ЗК-1", route, { Reservation("ЗК-1", "B-1", Quantity(3)), Reservation("ЗК-1", "B-2", Quantity(4)) });
    }
}

TEST(ShipmentTest, CountsPacksByBatch)
{
    const Shipment shipment = make_shipment();

    EXPECT_EQ(shipment.number(), "ОТГ-1");
    EXPECT_EQ(shipment.total_packs(), Quantity(7));
    EXPECT_EQ(shipment.packs_from_batch("B-1"), Quantity(3));
    EXPECT_TRUE(shipment.packs_from_batch("B-9").is_zero());
}

TEST(ShipmentTest, DispatchOccupiesVehicleAndDriver)
{
    Shipment   shipment = make_shipment();
    Van        van("VAN", Quantity(10), false);
    const auto driver = test::make_driver("V-1");

    shipment.dispatch(van, *driver, test::today());

    EXPECT_EQ(shipment.status(),        ShipmentStatus::in_transit);
    EXPECT_EQ(shipment.vehicle_plate(), "VAN");
    EXPECT_EQ(shipment.driver_id(),     "V-1");
    EXPECT_TRUE(van.is_on_trip());
    EXPECT_THROW(driver->ensure_can_leave(), errors::InvalidStateError);
    EXPECT_THROW(shipment.dispatch(van, *driver, test::today()), errors::InvalidStateError);
}

TEST(ShipmentTest, CompleteFreesVehicleAndDriver)
{
    Shipment   shipment = make_shipment();
    Van        van("VAN", Quantity(10), false);
    const auto driver = test::make_driver();
    EXPECT_THROW(shipment.complete(van, *driver), errors::InvalidStateError);

    shipment.dispatch(van, *driver, test::today());
    shipment.complete(van, *driver);

    EXPECT_EQ(shipment.status(), ShipmentStatus::delivered);
    EXPECT_FALSE(van.is_on_trip());
    EXPECT_NO_THROW(driver->ensure_can_leave());
}

TEST(ShipmentTest, RejectsEmptyShipment)
{
    const Route route(test::address(), test::address(), 10);

    EXPECT_THROW(Shipment("ОТГ-1", "ЗК-1", route, {}), errors::InvalidValueError);
    EXPECT_THROW(Shipment("", "ЗК-1", route, { Reservation("ЗК-1", "B-1", Quantity(3)) }), errors::InvalidValueError);
}
