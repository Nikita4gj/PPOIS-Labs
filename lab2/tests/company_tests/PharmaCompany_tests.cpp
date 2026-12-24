#include <gtest/gtest.h>

#include <memory>
#include <string>

import lab2.warehouse.InventoryCheck;
import lab2.company.PharmaCompany;
import lab2.quality.BatchRecall;
import lab2.sales.ProductReturn;
import lab2.common.Quantity;
import lab2.finance.Payment;
import lab2.sales.PriceList;
import lab2.sales.Discount;
import lab2.errors.Errors;
import lab2.staff.Payroll;
import lab2.common.Money;
import lab2.sales.Order;
import lab2.test_data;

using lab2::company::PharmaCompany;
using lab2::finance::PaymentMethod;
using lab2::quality::RecallSeverity;

using lab2::sales::ReturnReason;
using lab2::sales::OrderStatus;

using lab2::common::Quantity;
using lab2::common::Money;

namespace errors = lab2::errors;
namespace test   = lab2::test;

namespace {
    //* Компания, у которой на складе 100 упаковок OTC по 10 рублей, цена продажи 13 рублей
    class PharmaCompanyTest : public ::testing::Test
    {
        protected:
            PharmaCompanyTest()
            {
                receive("B-1", "OTC", 100);
            }

            void receive(const std::string& batch_number, const std::string& sku, int packs)
            {
                company.receive_batch(test::new_batch(batch_number, company.catalog().find(sku)),
                                      test::certificate(batch_number), Quantity(packs), test::today());
            }

            std::string confirmed_order(int packs)
            {
                const std::string number = company.create_order("APT", test::today()).number();
                company.add_to_order(number, "OTC", Quantity(packs), test::today());
                company.confirm_order(number, test::today());

                return number;
            }

            std::string closed_order(int packs)
            {
                const std::string number = confirmed_order(packs);
                company.ship_order(number, "K-1", "V-1", 10, test::today());
                company.deliver_order(number, test::today());
                company.pay_order(number, order(number).total(), PaymentMethod::bank_transfer, test::today());

                return number;
            }

            const lab2::sales::Order& order(const std::string& number) const
            {
                return company.sales().find_order(number);
            }

            PharmaCompany company = test::make_company();
    };
}

TEST_F(PharmaCompanyTest, ReceivingBatchPaysSupplierAndSetsPrice)
{
    const auto& drug = company.catalog().find("OTC");

    EXPECT_EQ(company.name(), "Тест");
    EXPECT_EQ(company.warehouse().available(drug, test::today()), Quantity(100));
    EXPECT_EQ(company.accounting().account().balance(), Money::from_rubles(9'000));
    EXPECT_EQ(company.sales().prices().price_of(drug), Money::from_rubles(13));
}

TEST_F(PharmaCompanyTest, RejectsBatchThatCompanyCannotPayFor)
{
    PharmaCompany poor_company = test::make_company(5);
    const auto&   drug         = poor_company.catalog().find("OTC");

    EXPECT_THROW(poor_company.receive_batch(test::new_batch("B-1", drug), test::certificate("B-1"), Quantity(1), test::today()),
                 errors::PaymentError);
    EXPECT_TRUE(poor_company.warehouse().available(drug, test::today()).is_zero());
}

TEST_F(PharmaCompanyTest, OrderGoesFromDraftToClosed)
{
    const std::string number = confirmed_order(10);
    EXPECT_EQ(order(number).status(), OrderStatus::confirmed);

    company.ship_order(number, "K-1", "V-1", 10, test::today());
    EXPECT_EQ(order(number).status(), OrderStatus::shipped);
    EXPECT_EQ(company.warehouse().on_hand("B-1"), Quantity(90));
    EXPECT_EQ(company.accounting().find_invoice(number).due(), test::today().plus_days(14));

    company.deliver_order(number, test::today());
    EXPECT_EQ(order(number).status(), OrderStatus::delivered);

    company.pay_order(number, Money::from_rubles(130), PaymentMethod::bank_transfer, test::today());
    EXPECT_EQ(order(number).status(), OrderStatus::closed);
    EXPECT_EQ(company.clients().find("APT").credit().used(), Money());
}

TEST_F(PharmaCompanyTest, PaidBeforeDeliveryClosesOnDelivery)
{
    const std::string number = confirmed_order(10);
    company.ship_order(number, "K-1", "V-1", 10, test::today());

    company.pay_order(number, Money::from_rubles(130), PaymentMethod::bank_transfer, test::today());
    EXPECT_EQ(order(number).status(), OrderStatus::shipped);

    company.deliver_order(number, test::today());
    EXPECT_EQ(order(number).status(), OrderStatus::closed);
}

TEST_F(PharmaCompanyTest, ClosedOrderGivesManagerBonus)
{
    static_cast<void>(closed_order(10));

    EXPECT_EQ(company.staff().find("M-1").bonus(), Money::from_rubles(13));
    EXPECT_EQ(company.staff().find("K-1").bonus(), Money::from_rubles(5));
}

TEST_F(PharmaCompanyTest, OrderClosesEvenWithoutManager)
{
    company.fire("M-1");

    const std::string number = closed_order(10);

    EXPECT_EQ(order(number).status(), OrderStatus::closed);
}

TEST_F(PharmaCompanyTest, FailedShippingLeavesStockUntouched)
{
    const std::string number = confirmed_order(10);

    EXPECT_THROW(company.ship_order(number, "K-1", "V-1", 1'000, test::today()), errors::InvalidValueError);
    EXPECT_THROW(company.ship_order(number, "K-9", "V-1", 10, test::today()),    errors::NotFoundError);
    EXPECT_EQ(company.warehouse().on_hand("B-1"), Quantity(100));
    EXPECT_EQ(order(number).status(), OrderStatus::confirmed);
}

TEST_F(PharmaCompanyTest, DraftCannotBeShippedOrDelivered)
{
    const std::string number = company.create_order("APT", test::today()).number();

    EXPECT_THROW(company.ship_order(number, "K-1", "V-1", 10, test::today()), errors::InvalidStateError);
    EXPECT_THROW(company.deliver_order(number, test::today()),                errors::InvalidStateError);
}

TEST_F(PharmaCompanyTest, ItemCanBeRemovedFromDraft)
{
    const std::string number = company.create_order("APT", test::today()).number();
    company.add_to_order(number, "OTC", Quantity(1), test::today());

    company.remove_from_order(number, "OTC");

    EXPECT_TRUE(order(number).items().empty());
}

TEST_F(PharmaCompanyTest, CancelledOrderReturnsStock)
{
    const std::string number = confirmed_order(10);

    company.cancel_order(number);

    EXPECT_EQ(order(number).status(), OrderStatus::cancelled);
    EXPECT_TRUE(company.warehouse().reservations().empty());
}

TEST_F(PharmaCompanyTest, RecallCancelsWaitingOrdersAndCountsSold)
{
    const std::string sold    = closed_order(10);
    const std::string waiting = confirmed_order(5);

    const auto recall = company.recall_batch("B-1", "посторонний запах", RecallSeverity::serious, test::today());

    EXPECT_EQ(recall.remaining(), Quantity(10));
    EXPECT_EQ(order(waiting).status(), OrderStatus::cancelled);
    EXPECT_EQ(order(sold).status(), OrderStatus::closed);
    EXPECT_TRUE(company.warehouse().available(company.catalog().find("OTC"), test::today()).is_zero());
    EXPECT_EQ(company.recalls().size(), 1U);
}

TEST_F(PharmaCompanyTest, RecoveredPacksAreCounted)
{
    static_cast<void>(closed_order(10));
    static_cast<void>(company.recall_batch("B-1", "брак", RecallSeverity::minor, test::today()));

    company.register_recovered("B-1", Quantity(4));

    EXPECT_EQ(company.recalls().front().remaining(), Quantity(6));
    EXPECT_THROW(company.register_recovered("B-2", Quantity(1)), errors::NotFoundError);
}

TEST_F(PharmaCompanyTest, RecalledStockIsWrittenOff)
{
    static_cast<void>(company.recall_batch("B-1", "брак", RecallSeverity::minor, test::today()));

    EXPECT_EQ(company.write_off(test::today()), Money::from_rubles(1'000));
    EXPECT_TRUE(company.warehouse().on_hand("B-1").is_zero());
}

TEST_F(PharmaCompanyTest, ReturnPaysClientBack)
{
    const std::string number         = closed_order(10);
    const Money       balance_before = company.accounting().account().balance();

    const Money refunded = company.accept_return(number, "OTC", Quantity(2), ReturnReason::excess, test::today());

    EXPECT_EQ(refunded, Money::from_rubles(26));
    EXPECT_EQ(company.accounting().account().balance(), balance_before - refunded);
    EXPECT_EQ(order(number).item("OTC").returnable(), Quantity(8));
}

TEST_F(PharmaCompanyTest, LateReturnIsRejectedAndMoneyStays)
{
    const std::string number = closed_order(10);

    EXPECT_THROW(static_cast<void>(company.accept_return(number, "OTC", Quantity(2), ReturnReason::excess, test::today().plus_days(15))),
                 errors::ReturnError);
    EXPECT_TRUE(company.accounting().refunds().empty());
}

TEST_F(PharmaCompanyTest, SalariesAreExpenseAndResetBonuses)
{
    static_cast<void>(closed_order(10));

    //* Три оклада по 1000, премии: менеджер 13, кладовщик 5, водитель 2 рубля
    EXPECT_EQ(company.pay_salaries(), Money::from_rubles(3'020));
    EXPECT_EQ(company.staff().find("M-1").bonus(), Money());
    EXPECT_EQ(company.payroll().paid_total(), Money::from_rubles(3'020));
}

TEST_F(PharmaCompanyTest, UnpaidSalariesKeepBonuses)
{
    PharmaCompany poor_company = test::make_company(100);

    EXPECT_THROW(static_cast<void>(poor_company.pay_salaries()), errors::PaymentError);
    EXPECT_EQ(poor_company.payroll().paid_total(), Money());
}

TEST_F(PharmaCompanyTest, StaffCanBeHiredFiredAndPromoted)
{
    company.hire(test::make_storekeeper("K-2"));
    company.raise_salary("K-2", 50);
    EXPECT_EQ(company.staff().find("K-2").salary(), Money::from_rubles(1'500));

    company.fire("K-2");
    EXPECT_THROW(static_cast<void>(company.staff().find("K-2")), errors::NotFoundError);
}

TEST_F(PharmaCompanyTest, InventoryCorrectsStock)
{
    lab2::warehouse::InventoryCheck check(test::today());
    check.record_count("B-1", Quantity(97));

    company.take_inventory(check);

    EXPECT_EQ(company.warehouse().on_hand("B-1"), Quantity(97));
}

TEST_F(PharmaCompanyTest, SuggestsCheapestAnalogInStock)
{
    company.add_drug(test::make_otc("ANALOG"));
    EXPECT_EQ(company.cheapest_analog("OTC", test::today()), nullptr);

    receive("B-2", "ANALOG", 5);

    ASSERT_NE(company.cheapest_analog("OTC", test::today()), nullptr);
    EXPECT_EQ(company.cheapest_analog("OTC", test::today())->sku(), "ANALOG");
}

TEST_F(PharmaCompanyTest, BrokenZoneStopsShipping)
{
    const std::string number = confirmed_order(10);
    company.record_temperature("ROOM", 40);

    EXPECT_THROW(company.ship_order(number, "K-1", "V-1", 10, test::today()), errors::StorageConditionError);
    EXPECT_EQ(order(number).status(), OrderStatus::confirmed);
}

TEST_F(PharmaCompanyTest, PaysVatAndServicesVehicles)
{
    static_cast<void>(closed_order(10));

    //* НДС 20% внутри 130 рублей
    EXPECT_EQ(company.pay_vat(), Money::from_rubles(21, 67));
    EXPECT_EQ(company.service_vehicles(), 0);
    EXPECT_EQ(company.delivery().shipments().size(), 1U);
}

TEST_F(PharmaCompanyTest, DiscountIsAppliedOnConfirm)
{
    company.add_discount(std::make_unique<lab2::sales::VolumeDiscount>("За объём", Quantity(10), 10));

    EXPECT_EQ(order(confirmed_order(10)).total(), Money::from_rubles(117));
}

TEST(PharmaCompanyConstructionTest, RejectsEmptyName)
{
    EXPECT_THROW(PharmaCompany("", test::make_warehouse(), test::make_accounting(), lab2::staff::Payroll(13, 1),
                               lab2::sales::PriceList("Основной")), errors::InvalidValueError);
}
