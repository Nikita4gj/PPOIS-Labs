#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <vector>

import lab2.warehouse.Reservation;
import lab2.warehouse.StorageZone;
import lab2.warehouse.Warehouse;
import lab2.common.Quantity;
import lab2.errors.Errors;
import lab2.common.Money;
import lab2.test_data;

using lab2::warehouse::Reservation;
using lab2::warehouse::Warehouse;
using lab2::warehouse::RoomZone;

using lab2::common::Quantity;
using lab2::common::Money;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(WarehouseTest, RejectsEmptyNameAndDuplicateZone)
{
    Warehouse warehouse = test::make_warehouse();

    EXPECT_THROW(Warehouse("", test::address()), errors::InvalidValueError);
    EXPECT_THROW(warehouse.add_zone(std::make_unique<RoomZone>("ROOM", Quantity(1), 60)), errors::DuplicateError);
    EXPECT_THROW(warehouse.add_zone(nullptr), errors::InvalidValueError);
    EXPECT_EQ(warehouse.zones().size(), 3U);
    EXPECT_EQ(warehouse.name(), "Склад");
}

TEST(WarehouseAcceptTest, PutsBatchIntoZoneOfItsKind)
{
    const auto drug       = test::make_otc();
    const auto cold       = test::make_cold();
    const auto controlled = test::make_controlled();
    Warehouse  warehouse  = test::make_warehouse();

    warehouse.accept(test::released_batch("R", *drug),       Quantity(1), test::today());
    warehouse.accept(test::released_batch("C", *cold),       Quantity(2), test::today());
    warehouse.accept(test::released_batch("S", *controlled), Quantity(3), test::today());

    EXPECT_EQ(warehouse.zones()[0]->used(), Quantity(1));
    EXPECT_EQ(warehouse.zones()[1]->used(), Quantity(2));
    EXPECT_EQ(warehouse.zones()[2]->used(), Quantity(3));
}

TEST(WarehouseAcceptTest, RejectsQuarantineExpiredDuplicateAndEmpty)
{
    const auto drug      = test::make_otc();
    Warehouse  warehouse = test::make_warehouse();
    warehouse.accept(test::released_batch("B-1", *drug), Quantity(1), test::today());

    EXPECT_THROW(warehouse.accept(test::new_batch("B-2", *drug), Quantity(1), test::today()),          errors::BatchBlockedError);
    EXPECT_THROW(warehouse.accept(test::released_batch("B-3", *drug, -1), Quantity(1), test::today()), errors::ExpiredBatchError);
    EXPECT_THROW(warehouse.accept(test::released_batch("B-1", *drug), Quantity(1), test::today()),     errors::DuplicateError);
    EXPECT_THROW(warehouse.accept(test::released_batch("B-4", *drug), Quantity(), test::today()),      errors::InvalidValueError);
}

TEST(WarehouseAcceptTest, RejectsWhenZoneIsFullOrBroken)
{
    const auto drug      = test::make_otc();
    const auto cold      = test::make_cold();
    Warehouse  warehouse = test::make_warehouse();
    warehouse.record_temperature("COLD", 15);

    EXPECT_THROW(warehouse.accept(test::released_batch("B-1", *drug), Quantity(501), test::today()), errors::CapacityError);
    EXPECT_THROW(warehouse.accept(test::released_batch("B-2", *cold), Quantity(1), test::today()),   errors::StorageConditionError);
    EXPECT_THROW(warehouse.record_temperature("НЕТ", 5), errors::NotFoundError);
}

//* FEFO: первой уходит партия, у которой раньше истекает срок, даже если на склад она пришла позже
TEST(WarehouseReserveTest, TakesBatchThatExpiresFirst)
{
    const auto drug      = test::make_otc();
    Warehouse  warehouse = test::make_warehouse();
    warehouse.accept(test::released_batch("LATE",  *drug, 200), Quantity(10), test::today());
    warehouse.accept(test::released_batch("EARLY", *drug, 20),  Quantity(10), test::today());

    warehouse.reserve("ЗК-1", *drug, Quantity(15), test::today());

    const std::vector<Reservation>& reservations = warehouse.reservations();
    ASSERT_EQ(reservations.size(), 2U);
    EXPECT_EQ(reservations[0].batch_number(), "EARLY");
    EXPECT_EQ(reservations[0].quantity(),     Quantity(10));
    EXPECT_EQ(reservations[1].batch_number(), "LATE");
    EXPECT_EQ(reservations[1].quantity(),     Quantity(5));
    EXPECT_EQ(warehouse.available(*drug, test::today()), Quantity(5));
}

TEST(WarehouseReserveTest, SkipsFullyReservedBatch)
{
    const auto drug      = test::make_otc();
    Warehouse  warehouse = test::make_warehouse();
    warehouse.accept(test::released_batch("EARLY", *drug, 20),  Quantity(10), test::today());
    warehouse.accept(test::released_batch("LATE",  *drug, 200), Quantity(10), test::today());

    warehouse.reserve("ЗК-1", *drug, Quantity(10), test::today());
    warehouse.reserve("ЗК-2", *drug, Quantity(1),  test::today());

    EXPECT_EQ(warehouse.reservations().back().batch_number(), "LATE");
}

TEST(WarehouseReserveTest, IgnoresBatchThatExpired)
{
    const auto drug      = test::make_otc();
    Warehouse  warehouse = test::make_warehouse();
    warehouse.accept(test::released_batch("EARLY", *drug, 20), Quantity(10), test::today());

    const auto after_expiry = test::today().plus_days(21);

    EXPECT_TRUE(warehouse.available(*drug, after_expiry).is_zero());
    EXPECT_THROW(warehouse.reserve("ЗК-1", *drug, Quantity(1), after_expiry), errors::InsufficientStockError);
}

TEST(WarehouseReserveTest, ShortageChangesNothing)
{
    const auto drug      = test::make_otc();
    Warehouse  warehouse = test::make_warehouse();
    warehouse.accept(test::released_batch("B-1", *drug), Quantity(10), test::today());

    EXPECT_THROW(warehouse.reserve("ЗК-1", *drug, Quantity(11), test::today()), errors::InsufficientStockError);
    EXPECT_TRUE(warehouse.reservations().empty());
    EXPECT_EQ(warehouse.available(*drug, test::today()), Quantity(10));
}

TEST(WarehouseReleaseTest, ReturnsStockToSale)
{
    const auto drug      = test::make_otc();
    Warehouse  warehouse = test::make_warehouse();
    warehouse.accept(test::released_batch("B-1", *drug), Quantity(10), test::today());
    warehouse.reserve("ЗК-1", *drug, Quantity(4), test::today());

    warehouse.release("ЗК-1");

    EXPECT_EQ(warehouse.available(*drug, test::today()), Quantity(10));
    EXPECT_TRUE(warehouse.reservations().empty());
}

TEST(WarehouseShipTest, RemovesReservedStockAndReturnsLots)
{
    const auto drug        = test::make_otc();
    const auto storekeeper = test::make_storekeeper();
    Warehouse  warehouse   = test::make_warehouse();
    warehouse.accept(test::released_batch("B-1", *drug), Quantity(10), test::today());
    warehouse.reserve("ЗК-1", *drug, Quantity(4), test::today());

    const std::vector<Reservation> lots = warehouse.ship("ЗК-1", *storekeeper, test::today());

    ASSERT_EQ(lots.size(), 1U);
    EXPECT_EQ(lots.front().quantity(), Quantity(4));
    EXPECT_EQ(warehouse.on_hand("B-1"), Quantity(6));
    EXPECT_THROW(warehouse.ship("ЗК-1", *storekeeper, test::today()), errors::NotFoundError);
}

TEST(WarehouseShipTest, SafeNeedsStorekeeperWithAccess)
{
    const auto drug        = test::make_controlled();
    const auto storekeeper = test::make_storekeeper();
    Warehouse  warehouse   = test::make_warehouse();
    warehouse.accept(test::released_batch("B-1", *drug), Quantity(10), test::today());
    warehouse.reserve("ЗК-1", *drug, Quantity(4), test::today());

    EXPECT_THROW(warehouse.ship("ЗК-1", *storekeeper, test::today()), errors::AccessDeniedError);
    EXPECT_EQ(warehouse.on_hand("B-1"), Quantity(10));

    storekeeper->grant_safe_access();
    EXPECT_NO_THROW(warehouse.ship("ЗК-1", *storekeeper, test::today()));
}

TEST(WarehouseShipTest, BatchExpiredAfterReservationIsNotShipped)
{
    const auto drug        = test::make_otc();
    const auto storekeeper = test::make_storekeeper();
    Warehouse  warehouse   = test::make_warehouse();
    warehouse.accept(test::released_batch("FRESH", *drug, 200), Quantity(10), test::today());
    warehouse.accept(test::released_batch("OLD",   *drug, 5),   Quantity(10), test::today());
    warehouse.reserve("ЗК-1", *drug, Quantity(15), test::today());

    EXPECT_THROW(warehouse.ship("ЗК-1", *storekeeper, test::today().plus_days(6)), errors::ExpiredBatchError);
    EXPECT_EQ(warehouse.on_hand("FRESH"), Quantity(10));
    EXPECT_EQ(warehouse.reservations().size(), 2U);
}

TEST(WarehouseRecallTest, RemovesBatchFromSaleAndNamesOrders)
{
    const auto drug      = test::make_otc();
    Warehouse  warehouse = test::make_warehouse();
    warehouse.accept(test::released_batch("B-1", *drug), Quantity(10), test::today());
    warehouse.reserve("ЗК-1", *drug, Quantity(4), test::today());

    const std::vector<std::string> affected = warehouse.recall("B-1");

    ASSERT_EQ(affected.size(), 1U);
    EXPECT_EQ(affected.front(), "ЗК-1");
    EXPECT_TRUE(warehouse.available(*drug, test::today()).is_zero());
    EXPECT_THROW(static_cast<void>(warehouse.recall("НЕТ")), errors::NotFoundError);
}

TEST(WarehouseStockTest, CountsValueAndWritesOffExpired)
{
    const auto drug      = test::make_otc();
    Warehouse  warehouse = test::make_warehouse();
    warehouse.accept(test::released_batch("FRESH", *drug, 200), Quantity(3), test::today());
    warehouse.accept(test::released_batch("OLD",   *drug, 5),   Quantity(2), test::today());

    EXPECT_EQ(warehouse.stock_value(), Money::from_rubles(50));
    EXPECT_EQ(warehouse.expiring_batches(test::today(), 30), std::vector<std::string>{ "OLD" });

    EXPECT_EQ(warehouse.write_off_unsellable(test::today().plus_days(6)), Money::from_rubles(20));
    EXPECT_EQ(warehouse.stock_value(), Money::from_rubles(30));
    EXPECT_TRUE(warehouse.expiring_batches(test::today(), 30).empty());
}

TEST(WarehouseStockTest, OnHandRejectsUnknownBatch)
{
    const Warehouse warehouse = test::make_warehouse();

    EXPECT_THROW(static_cast<void>(warehouse.on_hand("НЕТ")), errors::NotFoundError);
}
