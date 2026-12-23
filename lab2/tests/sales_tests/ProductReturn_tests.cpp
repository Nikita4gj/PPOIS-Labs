#include <gtest/gtest.h>

import lab2.sales.ProductReturn;
import lab2.common.Quantity;
import lab2.clients.Client;
import lab2.errors.Errors;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.sales.Order;
import lab2.test_data;

using lab2::sales::ProductReturn;
using lab2::sales::ReturnReason;
using lab2::sales::Order;

using lab2::common::Quantity;
using lab2::common::Money;

namespace errors = lab2::errors;
namespace test   = lab2::test;

namespace {
    //* Доставленный и оплаченный заказ на 10 упаковок по рублю
    Order closed_order(lab2::clients::Client& client, const lab2::catalog::Drug& drug)
    {
        Order order("ЗК-1", client, test::today());
        order.add_item(drug, Quantity(10), Money(100));
        order.confirm();
        order.mark_shipped();
        order.mark_delivered(test::today());
        order.close();

        return order;
    }

    ProductReturn request(const lab2::catalog::Drug& drug, int packs, ReturnReason reason, int days_after_delivery)
    {
        return ProductReturn("ВЗ-1", "ЗК-1", drug.sku(), Quantity(packs), reason, test::today().plus_days(days_after_delivery));
    }
}

TEST(ProductReturnTest, AppliesToOrderAndCountsMoney)
{
    const auto client = test::make_pharmacy();
    const auto drug   = test::make_otc();
    Order      order  = closed_order(*client, *drug);

    const ProductReturn product_return = request(*drug, 4, ReturnReason::excess, 14);
    product_return.apply_to(order);

    EXPECT_EQ(product_return.number(),       "ВЗ-1");
    EXPECT_EQ(product_return.order_number(), "ЗК-1");
    EXPECT_EQ(product_return.refund_amount(order), Money(400));
    EXPECT_EQ(order.item("OTC").returnable(), Quantity(6));
}

TEST(ProductReturnTest, WindowIsClosedAfterTwoWeeksExceptDefect)
{
    const auto  client = test::make_pharmacy();
    const auto  drug   = test::make_otc();
    const Order order  = closed_order(*client, *drug);

    EXPECT_THROW(request(*drug, 1, ReturnReason::wrong_item, 15).ensure_allowed(order), errors::ReturnError);
    EXPECT_NO_THROW(request(*drug, 1, ReturnReason::defect, 15).ensure_allowed(order));
}

TEST(ProductReturnTest, ControlledDrugIsNeverReturned)
{
    const auto  client = test::make_pharmacy();
    const auto  drug   = test::make_controlled();
    const Order order  = closed_order(*client, *drug);

    EXPECT_THROW(request(*drug, 1, ReturnReason::defect, 0).ensure_allowed(order), errors::ReturnError);
}

TEST(ProductReturnTest, RejectsMoreThanBoughtAndOpenOrder)
{
    const auto  client = test::make_pharmacy();
    const auto  drug   = test::make_otc();
    const Order order  = closed_order(*client, *drug);
    const Order draft("ЗК-2", *client, test::today());

    EXPECT_THROW(request(*drug, 11, ReturnReason::excess, 0).ensure_allowed(order), errors::ReturnError);
    EXPECT_THROW(request(*drug, 1, ReturnReason::excess, 0).ensure_allowed(draft),  errors::InvalidStateError);
}

TEST(ProductReturnTest, RejectsMissingData)
{
    EXPECT_THROW(ProductReturn("ВЗ-1", "", "OTC", Quantity(1), ReturnReason::excess, test::today()), errors::InvalidValueError);
    EXPECT_THROW(ProductReturn("ВЗ-1", "ЗК-1", "OTC", Quantity(), ReturnReason::excess, test::today()), errors::InvalidValueError);
}
