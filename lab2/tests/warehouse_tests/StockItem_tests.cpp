#include <gtest/gtest.h>

import lab2.warehouse.Reservation;
import lab2.warehouse.StockItem;
import lab2.common.Quantity;
import lab2.errors.Errors;
import lab2.test_data;

using lab2::warehouse::Reservation;
using lab2::warehouse::StockItem;

using lab2::common::Quantity;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(StockItemTest, ReserveReducesAvailableNotOnHand)
{
    const auto drug = test::make_otc();
    StockItem  item(test::released_batch("B-1", *drug), Quantity(10));

    item.reserve(Quantity(4));

    EXPECT_EQ(item.on_hand(),   Quantity(10));
    EXPECT_EQ(item.reserved(),  Quantity(4));
    EXPECT_EQ(item.available(), Quantity(6));
    EXPECT_THROW(item.reserve(Quantity(7)), errors::InsufficientStockError);
}

TEST(StockItemTest, ReleaseReturnsReserved)
{
    const auto drug = test::make_otc();
    StockItem  item(test::released_batch("B-1", *drug), Quantity(10));
    item.reserve(Quantity(4));

    item.release(Quantity(3));

    EXPECT_EQ(item.reserved(), Quantity(1));
    EXPECT_THROW(item.release(Quantity(2)), errors::InvalidValueError);
}

TEST(StockItemTest, ShipTakesOnlyReserved)
{
    const auto drug = test::make_otc();
    StockItem  item(test::released_batch("B-1", *drug), Quantity(10));
    item.reserve(Quantity(4));

    item.ship(Quantity(4));

    EXPECT_EQ(item.on_hand(), Quantity(6));
    EXPECT_TRUE(item.reserved().is_zero());
    EXPECT_THROW(item.ship(Quantity(1)), errors::InvalidValueError);
}

TEST(StockItemTest, WriteOffKeepsReserved)
{
    const auto drug = test::make_otc();
    StockItem  item(test::released_batch("B-1", *drug), Quantity(10));
    item.reserve(Quantity(4));

    EXPECT_EQ(item.write_off_free(), Quantity(6));
    EXPECT_EQ(item.on_hand(),        Quantity(4));
}

TEST(StockItemTest, CorrectionCannotGoBelowReserved)
{
    const auto drug = test::make_otc();
    StockItem  item(test::released_batch("B-1", *drug), Quantity(10));
    item.reserve(Quantity(4));

    EXPECT_THROW(item.correct_to(Quantity(3)), errors::InsufficientStockError);

    item.correct_to(Quantity(8));
    EXPECT_EQ(item.on_hand(), Quantity(8));
}

TEST(StockItemTest, RecallBlocksBatch)
{
    const auto drug = test::make_otc();
    StockItem  item(test::released_batch("B-1", *drug), Quantity(10));

    item.recall_batch();

    EXPECT_FALSE(item.batch().is_sellable(test::today()));
}

TEST(ReservationTest, KnowsItsOrderAndBatch)
{
    const Reservation reservation("ЗК-1", "B-1", Quantity(5));

    EXPECT_TRUE(reservation.belongs_to("ЗК-1"));
    EXPECT_FALSE(reservation.belongs_to("ЗК-2"));
    EXPECT_TRUE(reservation.is_from_batch("B-1"));
    EXPECT_FALSE(reservation.is_from_batch("B-2"));
    EXPECT_THROW(Reservation("ЗК-1", "B-1", Quantity()), errors::InvalidValueError);
}
