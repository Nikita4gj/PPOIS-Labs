#include <gtest/gtest.h>

import lab2.clients.Contract;
import lab2.common.Quantity;
import lab2.clients.Client;
import lab2.errors.Errors;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.test_data;

using lab2::clients::WholesalerClient;
using lab2::clients::HospitalClient;
using lab2::clients::PharmacyClient;
using lab2::clients::Contract;

using lab2::common::Quantity;
using lab2::common::Money;

using lab2::catalog::LicenseKind;

namespace errors = lab2::errors;
namespace test   = lab2::test;

namespace {
    HospitalClient hospital(int beds_count, bool is_state_funded)
    {
        return HospitalClient("HOSP", "Больница", test::address(), test::contacts(), Money(100), beds_count, is_state_funded);
    }

    WholesalerClient wholesaler(Money min_order_total)
    {
        return WholesalerClient("OPT", "Оптовик", test::address(), test::contacts(), Money(100), min_order_total);
    }
}

TEST(ClientTest, KeepsConstructorData)
{
    const auto client = test::make_pharmacy("APT");

    EXPECT_EQ(client->id(),      "APT");
    EXPECT_EQ(client->name(),    "Аптека");
    EXPECT_EQ(client->address(), test::address());
    EXPECT_EQ(client->contacts().phone(), "+375291112233");
}

TEST(ClientTest, RejectsEmptyId)
{
    EXPECT_THROW(static_cast<void>(test::make_pharmacy("")), errors::InvalidValueError);
}

TEST(ClientTest, DrugWithoutLicenseRequirementIsForEveryone)
{
    const WholesalerClient client = wholesaler(Money(1));

    EXPECT_NO_THROW(client.ensure_may_buy(*test::make_otc(), test::today()));
}

TEST(ClientTest, ControlledDrugNeedsItsOwnLicense)
{
    const auto client = test::make_pharmacy();

    EXPECT_NO_THROW(client->ensure_may_buy(*test::make_cold(), test::today()));
    EXPECT_THROW(client->ensure_may_buy(*test::make_controlled(), test::today()), errors::LicenseError);

    client->add_license(test::license(LicenseKind::controlled));
    EXPECT_NO_THROW(client->ensure_may_buy(*test::make_controlled(), test::today()));
}

TEST(ClientTest, ExpiredLicenseDoesNotCount)
{
    const auto client = test::make_pharmacy();

    const auto after_expiry = test::today().plus_days(test::LONG_LIFE_DAYS + 1);

    EXPECT_THROW(client->ensure_may_buy(*test::make_cold(), after_expiry), errors::LicenseError);
}

TEST(ClientTest, ActiveContractIsRequired)
{
    WholesalerClient client = wholesaler(Money(1));

    EXPECT_THROW(static_cast<void>(client.active_contract(test::today())), errors::ContractError);
    EXPECT_TRUE(client.needs_new_contract(test::today(), 30));

    client.sign_contract(Contract("Д-1", test::period_ending_in(100), 5));

    EXPECT_EQ(client.active_contract(test::today()).number(), "Д-1");
    EXPECT_FALSE(client.needs_new_contract(test::today(), 30));
    EXPECT_TRUE(client.needs_new_contract(test::today(), 100));
}

TEST(ClientTest, CreditIsTakenAndRepaid)
{
    const auto client = test::make_pharmacy();

    client->take_credit(Money(500));
    EXPECT_EQ(client->credit().used(), Money(500));

    client->repay_credit(Money(200));
    EXPECT_EQ(client->credit().used(), Money(300));
}

TEST(PharmacyClientTest, LargeChainGetsLongerDelay)
{
    PharmacyClient client("APT", "Аптека", test::address(), test::contacts(), Money(100));

    EXPECT_EQ(client.category(), "аптека");
    EXPECT_EQ(client.payment_delay_days(), 14);
    EXPECT_EQ(client.min_order_total(), Money());

    for(const char* city : { "Минск", "Брест", "Гомель", "Гродно", "Витебск" })
        client.open_outlet(test::address(city));

    EXPECT_TRUE(client.is_large_chain());
    EXPECT_EQ(client.payment_delay_days(), 30);
}

TEST(PharmacyClientTest, OutletsAreUnique)
{
    PharmacyClient client("APT", "Аптека", test::address(), test::contacts(), Money(100));

    client.open_outlet(test::address("Брест"));

    EXPECT_TRUE(client.has_outlet_in("Брест"));
    EXPECT_FALSE(client.has_outlet_in("Гомель"));
    EXPECT_THROW(client.open_outlet(test::address("Брест")), errors::DuplicateError);
}

TEST(HospitalClientTest, StateHospitalPaysLater)
{
    EXPECT_EQ(hospital(100, true).payment_delay_days(),  60);
    EXPECT_EQ(hospital(100, false).payment_delay_days(), 30);
    EXPECT_EQ(hospital(100, true).category(), "больница");
}

TEST(HospitalClientTest, MonthlyNeedDependsOnBeds)
{
    EXPECT_EQ(hospital(100, true).monthly_need(3), Quantity(300));
    EXPECT_THROW(static_cast<void>(hospital(100, true).monthly_need(-1)),        errors::InvalidValueError);
    EXPECT_THROW(static_cast<void>(hospital(100, true).monthly_need(1'000'000)), errors::InvalidValueError);
    EXPECT_THROW(hospital(0, true), errors::InvalidValueError);
}

TEST(WholesalerClientTest, HasMinimalOrder)
{
    EXPECT_EQ(wholesaler(Money(700)).min_order_total(), Money(700));
    EXPECT_EQ(wholesaler(Money(700)).payment_delay_days(), 45);
    EXPECT_EQ(wholesaler(Money(700)).category(), "оптовик");
    EXPECT_THROW(wholesaler(Money()), errors::InvalidValueError);
}

TEST(WholesalerClientTest, RegionsAreUnique)
{
    WholesalerClient client = wholesaler(Money(700));

    client.add_region("Брестская область");

    EXPECT_TRUE(client.serves_region("Брестская область"));
    EXPECT_FALSE(client.serves_region("Гомельская область"));
    EXPECT_THROW(client.add_region("Брестская область"), errors::DuplicateError);
    EXPECT_THROW(client.add_region(""), errors::InvalidValueError);
}
