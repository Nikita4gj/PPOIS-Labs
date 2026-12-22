#include <gtest/gtest.h>

#include <string>
#include <vector>

import lab2.warehouse.InventoryCheck;
import lab2.warehouse.Warehouse;
import lab2.common.Quantity;
import lab2.errors.Errors;
import lab2.test_data;

using lab2::warehouse::InventoryCheck;
using lab2::warehouse::Warehouse;

using lab2::common::Quantity;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(InventoryCheckTest, FindsAndFixesDiscrepancies)
{
    const auto drug      = test::make_otc();
    Warehouse  warehouse = test::make_warehouse();
    warehouse.accept(test::released_batch("SAME",  *drug), Quantity(10), test::today());
    warehouse.accept(test::released_batch("WRONG", *drug), Quantity(10), test::today());

    InventoryCheck check(test::today());
    check.record_count("SAME",  Quantity(10));
    check.record_count("WRONG", Quantity(8));

    EXPECT_EQ(check.date(), test::today());
    EXPECT_EQ(check.discrepancies(warehouse), std::vector<std::string>{ "WRONG" });

    check.apply_to(warehouse);

    EXPECT_EQ(warehouse.on_hand("WRONG"), Quantity(8));
    EXPECT_EQ(warehouse.on_hand("SAME"),  Quantity(10));
}

TEST(InventoryCheckTest, AppliedOnlyOnce)
{
    Warehouse      warehouse = test::make_warehouse();
    InventoryCheck check(test::today());

    check.apply_to(warehouse);

    EXPECT_THROW(check.apply_to(warehouse), errors::InvalidStateError);
    EXPECT_THROW(check.record_count("B-1", Quantity(1)), errors::InvalidStateError);
}
