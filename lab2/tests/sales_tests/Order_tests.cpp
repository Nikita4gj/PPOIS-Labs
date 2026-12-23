#include <gtest/gtest.h>

import lab2.common.Quantity;
import lab2.errors.Errors;
import lab2.common.Money;
import lab2.sales.Order;
import lab2.test_data;

using lab2::sales::OrderStatus;
using lab2::sales::Order;

using lab2::common::Quantity;
using lab2::common::Money;

namespace errors = lab2::errors;
namespace sales  = lab2::sales;
namespace test   = lab2::test;

TEST(OrderTest, SameDrugIsMergedIntoOneItem)
{
    const auto drug   = test::make_otc();
    const auto client = test::make_pharmacy();
    Order      order("ЗК-1", *client, test::today());

    order.add_item(*drug, Quantity(2), Money(100));
    order.add_item(*drug, Quantity(3), Money(100));

    ASSERT_EQ(order.items().size(), 1U);
    EXPECT_EQ(order.quantity_of("OTC"), Quantity(5));
    EXPECT_EQ(order.total(), Money(500));
    EXPECT_EQ(order.created(), test::today());
}

TEST(OrderTest, TotalsAndDrugsCoverAllItems)
{
    const auto first  = test::make_otc("A");
    const auto second = test::make_otc("B");
    const auto client = test::make_pharmacy();
    Order      order("ЗК-1", *client, test::today());

    order.add_item(*first,  Quantity(2), Money(100));
    order.add_item(*second, Quantity(3), Money(10));

    EXPECT_EQ(order.total_packs(), Quantity(5));
    EXPECT_EQ(order.total(), Money(230));
    EXPECT_EQ(order.drugs().size(), 2U);
    EXPECT_TRUE(order.quantity_of("C").is_zero());
}

TEST(OrderTest, RemovesItem)
{
    const auto drug   = test::make_otc();
    const auto client = test::make_pharmacy();
    Order      order("ЗК-1", *client, test::today());
    order.add_item(*drug, Quantity(2), Money(100));

    order.remove_item("OTC");

    EXPECT_TRUE(order.items().empty());
    EXPECT_THROW(order.remove_item("OTC"), errors::NotFoundError);
}

TEST(OrderTest, UnknownItemIsReported)
{
    const auto client = test::make_pharmacy();
    Order      order("ЗК-1", *client, test::today());

    EXPECT_THROW(static_cast<void>(order.item("OTC")), errors::NotFoundError);
    EXPECT_THROW(order.apply_discount("OTC", 5),       errors::NotFoundError);
}

TEST(OrderStatusTest, GoesThroughWholeLifeCycle)
{
    const auto drug   = test::make_otc();
    const auto client = test::make_pharmacy();
    Order      order("ЗК-1", *client, test::today());
    order.add_item(*drug, Quantity(2), Money(100));

    order.confirm();
    EXPECT_EQ(order.status(), OrderStatus::confirmed);

    order.mark_shipped();
    EXPECT_EQ(order.status(), OrderStatus::shipped);

    order.mark_delivered(test::today());
    EXPECT_EQ(order.status(), OrderStatus::delivered);

    order.close();
    EXPECT_EQ(order.status(), OrderStatus::closed);
}

TEST(OrderStatusTest, RejectsSkippedAndBackwardTransitions)
{
    const auto drug   = test::make_otc();
    const auto client = test::make_pharmacy();
    Order      order("ЗК-1", *client, test::today());
    order.add_item(*drug, Quantity(2), Money(100));

    EXPECT_THROW(order.mark_shipped(), errors::InvalidStateError);
    EXPECT_THROW(order.close(),        errors::InvalidStateError);

    order.confirm();
    order.mark_shipped();

    EXPECT_THROW(order.confirm(), errors::InvalidStateError);
    EXPECT_THROW(order.cancel(),  errors::InvalidStateError);
}

TEST(OrderStatusTest, CancelledOrderIsFinal)
{
    const auto client = test::make_pharmacy();
    Order      order("ЗК-1", *client, test::today());

    order.cancel();

    EXPECT_EQ(order.status(), OrderStatus::cancelled);
    EXPECT_THROW(order.cancel(), errors::InvalidStateError);
}

TEST(OrderStatusTest, EmptyOrderCannotBeConfirmed)
{
    const auto client = test::make_pharmacy();
    Order      order("ЗК-1", *client, test::today());

    EXPECT_THROW(order.confirm(), errors::InvalidValueError);
    EXPECT_EQ(order.status(), OrderStatus::draft);
}

TEST(OrderStatusTest, ConfirmedOrderCannotBeEdited)
{
    const auto drug   = test::make_otc();
    const auto client = test::make_pharmacy();
    Order      order("ЗК-1", *client, test::today());
    order.add_item(*drug, Quantity(2), Money(100));
    order.confirm();

    EXPECT_THROW(order.add_item(*drug, Quantity(1), Money(100)), errors::InvalidStateError);
    EXPECT_THROW(order.remove_item("OTC"),                       errors::InvalidStateError);
    EXPECT_THROW(order.apply_discount("OTC", 5),                 errors::InvalidStateError);
}

TEST(OrderReturnTest, NeedsClosedOrder)
{
    const auto drug   = test::make_otc();
    const auto client = test::make_pharmacy();
    Order      order("ЗК-1", *client, test::today());
    order.add_item(*drug, Quantity(2), Money(100));

    EXPECT_THROW(order.register_return("OTC", Quantity(1)), errors::InvalidStateError);
    EXPECT_THROW(static_cast<void>(order.days_since_delivery(test::today())), errors::InvalidStateError);

    order.confirm();
    order.mark_shipped();
    order.mark_delivered(test::today());
    order.close();

    order.register_return("OTC", Quantity(1));
    EXPECT_EQ(order.item("OTC").returnable(), Quantity(1));
    EXPECT_EQ(order.days_since_delivery(test::today().plus_days(3)), 3);
    EXPECT_THROW(order.register_return("НЕТ", Quantity(1)), errors::NotFoundError);
}

TEST(OrderTest, RejectsEmptyNumber)
{
    const auto client = test::make_pharmacy();

    EXPECT_THROW(Order("", *client, test::today()), errors::InvalidValueError);
}

TEST(OrderStatusTest, EveryStatusHasName)
{
    EXPECT_EQ(sales::to_string(OrderStatus::draft),     "черновик");
    EXPECT_EQ(sales::to_string(OrderStatus::confirmed), "подтверждён");
    EXPECT_EQ(sales::to_string(OrderStatus::shipped),   "отгружен");
    EXPECT_EQ(sales::to_string(OrderStatus::delivered), "доставлен");
    EXPECT_EQ(sales::to_string(OrderStatus::closed),    "закрыт");
    EXPECT_EQ(sales::to_string(OrderStatus::cancelled), "отменён");
}
