#include <gtest/gtest.h>

import lab2.common.Quantity;
import lab2.sales.Discount;
import lab2.errors.Errors;
import lab2.common.Money;
import lab2.sales.Order;
import lab2.test_data;

using lab2::sales::ContractDiscount;
using lab2::sales::VolumeDiscount;
using lab2::sales::Order;

using lab2::common::Quantity;
using lab2::common::Money;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(VolumeDiscountTest, WorksFromThreshold)
{
    const VolumeDiscount discount("За объём", Quantity(10), 8);
    const auto           drug   = test::make_otc();
    const auto           client = test::make_pharmacy();
    Order                order("ЗК-1", *client, test::today());

    order.add_item(*drug, Quantity(9), Money(100));
    EXPECT_EQ(discount.percent_for(order, order.item("OTC"), test::today()), 0);

    order.add_item(*drug, Quantity(1), Money(100));
    EXPECT_EQ(discount.percent_for(order, order.item("OTC"), test::today()), 8);
    EXPECT_EQ(discount.name(), "За объём");
}

TEST(ContractDiscountTest, IsLimitedByCompany)
{
    const auto drug   = test::make_otc();
    const auto client = test::make_pharmacy();
    Order      order("ЗК-1", *client, test::today());
    order.add_item(*drug, Quantity(1), Money(100));

    EXPECT_EQ(ContractDiscount("По договору", 15).percent_for(order, order.item("OTC"), test::today()), 5);
    EXPECT_EQ(ContractDiscount("По договору", 3).percent_for(order, order.item("OTC"), test::today()),  3);
}

TEST(DiscountTest, RejectsWrongPercentAndEmptyName)
{
    EXPECT_THROW(VolumeDiscount("За объём", Quantity(1), 101), errors::InvalidValueError);
    EXPECT_THROW(ContractDiscount("По договору", -1),          errors::InvalidValueError);
    EXPECT_THROW(ContractDiscount("", 1),                      errors::InvalidValueError);
}
