module;

#include <format>
#include <string>

module lab2.company.CompanyReport;

import lab2.warehouse.Warehouse;
import lab2.finance.Accounting;
import lab2.sales.OrderDesk;
import lab2.common.Money;
import lab2.common.Date;
import lab2.sales.Order;

namespace lab2::company {
    namespace {
        //* О партиях, которым осталось меньше, отчёт предупреждает
        constexpr int EXPIRING_SOON_DAYS = 30;
    }

    CompanyReport::CompanyReport(common::Date date, const sales::OrderDesk& sales, const finance::Accounting& accounting,
                                 const warehouse::Warehouse& warehouse)
        : date_(date),
          income_(accounting.income()),
          expenses_(accounting.expenses()),
          profit_(accounting.profit()),
          profit_tax_(accounting.profit_tax()),
          receivable_(accounting.receivable()),
          stock_value_(warehouse.stock_value()),
          closed_orders_(sales.count_with_status(sales::OrderStatus::closed)),
          orders_in_work_(sales.count_in_work()),
          overdue_invoices_(accounting.overdue_count(date)),
          expiring_batches_(warehouse.expiring_batches(date, EXPIRING_SOON_DAYS))
    {}

    common::Money CompanyReport::net_profit() const
    {
        return profit_ - profit_tax_;
    }

    bool CompanyReport::has_warnings() const noexcept
    {
        return overdue_invoices_ > 0 || !expiring_batches_.empty();
    }

    std::string CompanyReport::to_text() const
    {
        std::string text = std::format("Отчёт на {}\n", date_.to_string());

        text += std::format("  Доход: {}\n", income_.to_string());
        text += std::format("  Расходы: {}\n", expenses_.to_string());
        text += std::format("  Прибыль до налога: {}\n", profit_.to_string());
        text += std::format("  Прибыль после налога: {}\n", net_profit().to_string());
        text += std::format("  Должны клиенты: {}\n", receivable_.to_string());
        text += std::format("  Товар на складе: {}\n", stock_value_.to_string());
        text += std::format("  Заказов закрыто: {}, в работе: {}\n", closed_orders_, orders_in_work_);

        if(!has_warnings())
            return text;

        text += std::format("  Внимание, просроченных счетов: {}\n", overdue_invoices_);

        for(const std::string& batch_number : expiring_batches_)
            text += std::format("  Внимание, скоро истекает или уже истёк срок партии {}\n", batch_number);

        return text;
    }
}
