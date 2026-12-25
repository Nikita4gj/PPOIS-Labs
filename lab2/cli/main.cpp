#include <exception>
#include <iostream>
#include <chrono>

import lab2.company.PharmaCompany;
import lab2.cli.demo_data;
import lab2.common.Date;
import lab2.cli.Menu;

namespace {
    //* Единственное место, где программа смотрит на системные часы. Дальше дата передаётся параметром
    lab2::common::Date current_date()
    {
        const auto now = std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now());

        const std::chrono::year_month_day calendar_date(now);

        return lab2::common::Date(static_cast<int>(calendar_date.year()),
                                  static_cast<unsigned>(calendar_date.month()),
                                  static_cast<unsigned>(calendar_date.day()));
    }
}

int main()
{
    try
    {
        const lab2::common::Date today = current_date();

        lab2::company::PharmaCompany company = lab2::cli::make_demo_company(today);
        lab2::cli::Menu              menu(std::cin, std::cout, company, today);

        menu.run();
    }
    catch(const std::exception& error)
    {
        std::cerr << "Программа остановлена: " << error.what() << '\n';
        return 1;
    }
}
