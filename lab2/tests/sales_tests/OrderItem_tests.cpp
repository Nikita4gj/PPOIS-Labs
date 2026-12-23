#include <gtest/gtest.h>

import lab2.common.Quantity;
import lab2.sales.OrderItem;
import lab2.errors.Errors;
import lab2.common.Money;
import lab2.test_data;

using lab2::sales::OrderItem;

using lab2::common::Quantity;
using lab2::common::Money;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(OrderItemTest, TotalIncludesDiscount)
{
    const auto drug = test::make_otc();
    OrderItem  item(*drug, Quantity(10), Money(200));
    EXPECT_EQ(item.total(), Money(2000));

    item.apply_discount(10);

    EXPECT_EQ(item.discount_percent(), 10);
    EXPECT_EQ(item.total(), Money(1800));
    EXPECT_EQ(item.cost_of(Quantity(1)), Money(180));
    EXPECT_THROW(item.apply_discount(101), errors::InvalidValueError);
}

TEST(OrderItemTest, IncreaseAddsPacks)
{
    const auto drug = test::make_otc();
    OrderItem  item(*drug, Quantity(10), Money(200));

    item.increase(Quantity(5));

    EXPECT_EQ(item.quantity(), Quantity(15));
}

TEST(OrderItemTest, CannotReturnMoreThanBought)
{
    const auto drug = test::make_otc();
    OrderItem  item(*drug, Quantity(10), Money(200));

    item.register_return(Quantity(7));

    EXPECT_EQ(item.returnable(), Quantity(3));
    EXPECT_THROW(item.register_return(Quantity(4)), errors::ReturnError);
}

TEST(OrderItemTest, RejectsZeroQuantityAndPrice)
{
    const auto drug = test::make_otc();

    EXPECT_THROW(OrderItem(*drug, Quantity(), Money(1)), errors::InvalidValueError);
    EXPECT_THROW(OrderItem(*drug, Quantity(1), Money()), errors::InvalidValueError);
}
