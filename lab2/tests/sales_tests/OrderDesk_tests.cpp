#include <gtest/gtest.h>

#include <memory>

import lab2.warehouse.Warehouse;
import lab2.clients.Contract;
import lab2.common.Quantity;
import lab2.sales.OrderDesk;
import lab2.sales.PriceList;
import lab2.clients.Client;
import lab2.sales.Discount;
import lab2.errors.Errors;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.sales.Order;
import lab2.test_data;

using lab2::sales::ContractDiscount;
using lab2::sales::VolumeDiscount;
using lab2::sales::OrderStatus;
using lab2::sales::OrderDesk;
using lab2::sales::PriceList;
using lab2::sales::Order;

using lab2::common::Quantity;
using lab2::common::Money;

namespace errors = lab2::errors;
namespace test   = lab2::test;

namespace {
    //* Аптека, один препарат по 10 рублей и 200 упаковок на складе
    class OrderDeskTest : public ::testing::Test
    {
        protected:
            OrderDeskTest()
            {
                desk.set_price(*drug, Money::from_rubles(10), 0);
                warehouse.accept(test::released_batch("B-1", *drug, 100), Quantity(200), test::today());
            }

            std::unique_ptr<lab2::catalog::Drug>            drug      = test::make_otc();
            std::unique_ptr<lab2::clients::PharmacyClient>  client    = test::make_pharmacy();
            lab2::warehouse::Warehouse                      warehouse = test::make_warehouse();
            OrderDesk                                       desk{ PriceList("Основной") };
    };
}

TEST_F(OrderDeskTest, ConfirmTakesCreditAndReservesStock)
{
    Order& order = desk.create_order(*client, test::today());
    desk.add_item(order, *drug, Quantity(20), test::today());

    desk.confirm(order, warehouse, test::today());

    EXPECT_EQ(order.status(), OrderStatus::confirmed);
    EXPECT_EQ(client->credit().used(), Money::from_rubles(200));
    EXPECT_EQ(warehouse.available(*drug, test::today()), Quantity(180));
}

TEST_F(OrderDeskTest, BestDiscountWinsInsteadOfSum)
{
    desk.add_discount(std::make_unique<ContractDiscount>("По договору", 15));
    desk.add_discount(std::make_unique<VolumeDiscount>("За объём", Quantity(50), 8));

    Order& order = desk.create_order(*client, test::today());
    desk.add_item(order, *drug, Quantity(50), test::today());
    desk.confirm(order, warehouse, test::today());

    EXPECT_EQ(order.item("OTC").discount_percent(), 8);
    EXPECT_EQ(order.total(), Money::from_rubles(460));
    EXPECT_THROW(desk.add_discount(nullptr), errors::InvalidValueError);
}

TEST_F(OrderDeskTest, RejectsOrderAboveCreditAndReservesNothing)
{
    Order& order = desk.create_order(*client, test::today());
    desk.add_item(order, *drug, Quantity(101), test::today());

    EXPECT_THROW(desk.confirm(order, warehouse, test::today()), errors::CreditLimitError);
    EXPECT_EQ(order.status(), OrderStatus::draft);
    EXPECT_TRUE(warehouse.reservations().empty());
}

TEST_F(OrderDeskTest, RejectsShortageAndKeepsCredit)
{
    Order& order = desk.create_order(*client, test::today());
    desk.add_item(order, *drug, Quantity(201), test::today());

    EXPECT_THROW(desk.confirm(order, warehouse, test::today()), errors::InsufficientStockError);
    EXPECT_EQ(client->credit().used(), Money());
}

TEST_F(OrderDeskTest, RejectsClientWithoutActiveContract)
{
    Order& order = desk.create_order(*client, test::today());
    desk.add_item(order, *drug, Quantity(1), test::today());

    const auto after_contract = test::today().plus_days(test::LONG_LIFE_DAYS + 1);

    EXPECT_THROW(desk.confirm(order, warehouse, after_contract), errors::ContractError);
}

TEST_F(OrderDeskTest, RejectsEmptyOrderAndSecondConfirm)
{
    Order& order = desk.create_order(*client, test::today());
    EXPECT_THROW(desk.confirm(order, warehouse, test::today()), errors::InvalidValueError);

    desk.add_item(order, *drug, Quantity(1), test::today());
    desk.confirm(order, warehouse, test::today());
    EXPECT_THROW(desk.confirm(order, warehouse, test::today()), errors::InvalidStateError);
}

TEST_F(OrderDeskTest, ControlledDrugNeedsLicenseAndHasLimit)
{
    const auto controlled = test::make_controlled();
    desk.set_price(*controlled, Money::from_rubles(1), 0);
    Order& order = desk.create_order(*client, test::today());

    EXPECT_THROW(desk.add_item(order, *controlled, Quantity(1), test::today()), errors::LicenseError);

    client->add_license(test::license(lab2::catalog::LicenseKind::controlled));
    desk.add_item(order, *controlled, Quantity(50), test::today());

    //* Предел считается на весь заказ, а не на одно добавление
    EXPECT_THROW(desk.add_item(order, *controlled, Quantity(1), test::today()), errors::InvalidValueError);
}

TEST_F(OrderDeskTest, RejectsOrderBelowMinimum)
{
    lab2::clients::WholesalerClient wholesaler("OPT", "Оптовик", test::address(), test::contacts(),
                                               Money::from_rubles(1000), Money::from_rubles(500));
    wholesaler.sign_contract(lab2::clients::Contract("Д-2", test::period_ending_in(100), 0));

    Order& order = desk.create_order(wholesaler, test::today());
    desk.add_item(order, *drug, Quantity(49), test::today());

    EXPECT_THROW(desk.confirm(order, warehouse, test::today()), errors::InvalidValueError);
}

TEST_F(OrderDeskTest, CancelReturnsCreditAndStock)
{
    Order& order = desk.create_order(*client, test::today());
    desk.add_item(order, *drug, Quantity(20), test::today());
    desk.confirm(order, warehouse, test::today());

    desk.cancel(order, warehouse);

    EXPECT_EQ(order.status(), OrderStatus::cancelled);
    EXPECT_EQ(client->credit().used(), Money());
    EXPECT_EQ(warehouse.available(*drug, test::today()), Quantity(200));
}

TEST_F(OrderDeskTest, CancelledDraftDoesNotTouchCredit)
{
    Order& order = desk.create_order(*client, test::today());

    EXPECT_NO_THROW(desk.cancel(order, warehouse));
    EXPECT_EQ(order.status(), OrderStatus::cancelled);
}

TEST_F(OrderDeskTest, CountsOrdersByStatus)
{
    Order& confirmed = desk.create_order(*client, test::today());
    desk.add_item(confirmed, *drug, Quantity(1), test::today());
    desk.confirm(confirmed, warehouse, test::today());
    static_cast<void>(desk.create_order(*client, test::today()));

    EXPECT_EQ(desk.count_with_status(OrderStatus::draft), 1);
    EXPECT_EQ(desk.count_in_work(), 1);
    EXPECT_EQ(desk.orders().size(), 2U);
    EXPECT_TRUE(desk.prices().has_price(*drug));
}

//* Ссылка на первый заказ верна и после того, как вектор вырос
TEST_F(OrderDeskTest, OrderReferenceSurvivesNewOrders)
{
    Order& first = desk.create_order(*client, test::today());

    for(int count = 0; count < 100; ++count)
        static_cast<void>(desk.create_order(*client, test::today()));

    EXPECT_EQ(first.number(), "ЗК-1");
    EXPECT_EQ(&desk.find_order("ЗК-1"), &first);
    EXPECT_THROW(static_cast<void>(desk.find_order("ЗК-999")), errors::NotFoundError);
}
