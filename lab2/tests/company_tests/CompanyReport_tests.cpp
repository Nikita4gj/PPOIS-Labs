#include <gtest/gtest.h>

#include <string>

import lab2.company.CompanyReport;
import lab2.company.PharmaCompany;
import lab2.common.Quantity;
import lab2.common.Money;
import lab2.test_data;

using lab2::company::CompanyReport;
using lab2::company::PharmaCompany;

using lab2::common::Quantity;
using lab2::common::Money;

namespace test = lab2::test;

TEST(CompanyReportTest, NewCompanyHasNothingToWarnAbout)
{
    const PharmaCompany company = test::make_company();
    const CompanyReport report  = company.report(test::today());

    EXPECT_EQ(report.date(), test::today());
    EXPECT_EQ(report.profit(), Money());
    EXPECT_FALSE(report.has_warnings());
    EXPECT_EQ(report.to_text().find("Внимание"), std::string::npos);
}

TEST(CompanyReportTest, WarnsAboutExpiringBatch)
{
    PharmaCompany company = test::make_company();
    company.receive_batch(test::new_batch("OLD", company.catalog().find("OTC"), 10), test::certificate("OLD"), Quantity(1), test::today());

    const CompanyReport report = company.report(test::today());

    EXPECT_TRUE(report.has_warnings());
    EXPECT_NE(report.to_text().find("партии OLD"), std::string::npos);
    EXPECT_NE(report.to_text().find("Товар на складе: 10.00 руб."), std::string::npos);
}

TEST(CompanyReportTest, NetProfitIsAfterTax)
{
    PharmaCompany company = test::make_company();
    company.receive_batch(test::new_batch("B-1", company.catalog().find("OTC")), test::certificate("B-1"), Quantity(1), test::today());

    const CompanyReport report = company.report(test::today());

    //* Убыток налогом не облагается, поэтому до и после налога он одинаковый
    EXPECT_EQ(report.profit(),     Money::from_rubles(-10));
    EXPECT_EQ(report.net_profit(), Money::from_rubles(-10));
}

//* Отчёт это снимок: он не меняется, когда компания работает дальше
TEST(CompanyReportTest, IsSnapshot)
{
    PharmaCompany       company = test::make_company();
    const CompanyReport before  = company.report(test::today());

    static_cast<void>(company.pay_salaries());

    EXPECT_EQ(before.profit(), Money());
    EXPECT_EQ(company.report(test::today()).profit(), Money::from_rubles(-3'000));
}
