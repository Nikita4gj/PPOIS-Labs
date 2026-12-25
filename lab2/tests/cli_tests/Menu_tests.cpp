#include <gtest/gtest.h>

#include <sstream>
#include <string>

import lab2.company.PharmaCompany;
import lab2.cli.demo_data;
import lab2.test_data;
import lab2.cli.Menu;

namespace test = lab2::test;
namespace cli  = lab2::cli;

namespace {
    //* Каждая строка input это один ответ пользователя
    std::string run_menu(const std::string& input)
    {
        std::istringstream in(input);
        std::ostringstream out;

        lab2::company::PharmaCompany company = cli::make_demo_company(test::today());
        cli::Menu                    menu(in, out, company, test::today());

        menu.run();

        return out.str();
    }

    ::testing::AssertionResult contains(const std::string& text, const std::string& part)
    {
        if(text.find(part) != std::string::npos)
            return ::testing::AssertionSuccess();

        return ::testing::AssertionFailure() << "нет «" << part << "» в выводе:\n" << text;
    }
}

TEST(MenuTest, ExitsOnZeroAndOnEndOfInput)
{
    EXPECT_FALSE(contains(run_menu("0\n"), "Ввод закончился"));
    EXPECT_TRUE(contains(run_menu(""), "Ввод закончился"));
}

TEST(MenuTest, RepeatsQuestionOnWrongNumber)
{
    const std::string output = run_menu("abc\n999\n12abc\n0\n");

    EXPECT_TRUE(contains(output, "Нужно целое число"));
}

TEST(MenuTest, DomainErrorDoesNotStopMenu)
{
    const std::string output = run_menu("12\nНЕТ\n7\n0\n");

    EXPECT_TRUE(contains(output, "Отказ: Заказа НЕТ нет"));
    EXPECT_TRUE(contains(output, "Отчёт на 15.06.2026"));
}

TEST(MenuTest, OrderGoesFromCreationToPayment)
{
    const std::string make_order = "8\nAPT\nPARA\n100\n0\n";
    const std::string ship       = "11\nЗК-1\nK-1\nV-1\n15\n";
    const std::string deliver    = "12\nЗК-1\n";
    const std::string pay        = "13\nЗК-1\n287\n0\n0\n";

    const std::string output = run_menu(make_order + ship + deliver + pay + "5\n0\n");

    EXPECT_TRUE(contains(output, "Заказ ЗК-1 подтверждён на 287.00 руб."));
    EXPECT_TRUE(contains(output, "Выставлен счёт СЧ-1"));
    EXPECT_TRUE(contains(output, "Заказ ЗК-1 доставлен"));
    EXPECT_TRUE(contains(output, "осталось 0.00 руб."));
    EXPECT_TRUE(contains(output, "Аптека Здоровье, закрыт"));
}
