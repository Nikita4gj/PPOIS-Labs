#include <gtest/gtest.h>

import lab2.sales.PriceList;
import lab2.errors.Errors;
import lab2.common.Money;
import lab2.test_data;

using lab2::sales::PriceList;
using lab2::common::Money;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(PriceListTest, PriceIsPurchasePlusMarkup)
{
    const auto drug = test::make_otc();
    PriceList  prices("Основной");
    EXPECT_FALSE(prices.has_price(*drug));

    prices.set_price(*drug, Money(1000), 30);

    EXPECT_EQ(prices.name(), "Основной");
    EXPECT_TRUE(prices.has_price(*drug));
    EXPECT_EQ(prices.price_of(*drug), Money(1300));
}

TEST(PriceListTest, MarkupLimitDependsOnDrug)
{
    const auto otc        = test::make_otc();
    const auto controlled = test::make_controlled();
    PriceList  prices("Основной");

    EXPECT_NO_THROW(prices.set_price(*otc, Money(1000), 30));
    EXPECT_THROW(prices.set_price(*controlled, Money(1000), 30), errors::InvalidValueError);
    EXPECT_THROW(prices.set_price(*otc, Money(1000), -1),        errors::InvalidValueError);
    EXPECT_THROW(prices.set_price(*otc, Money(), 10),            errors::InvalidValueError);
}

TEST(PriceListTest, RejectsDrugWithoutPriceAndEmptyName)
{
    const auto      drug = test::make_otc();
    const PriceList prices("Основной");

    EXPECT_THROW(static_cast<void>(prices.price_of(*drug)), errors::NotFoundError);
    EXPECT_THROW(PriceList(""), errors::InvalidValueError);
}

TEST(PriceListTest, CheapestIgnoresDrugsWithoutPrice)
{
    const auto expensive = test::make_otc("A");
    const auto cheap     = test::make_otc("B");
    const auto unpriced  = test::make_otc("C");
    PriceList  prices("Основной");
    prices.set_price(*expensive, Money(900), 0);
    prices.set_price(*cheap,     Money(500), 0);

    EXPECT_EQ(prices.cheapest({ unpriced.get(), expensive.get(), cheap.get() }), cheap.get());
    EXPECT_EQ(prices.cheapest({ unpriced.get() }), nullptr);
}
