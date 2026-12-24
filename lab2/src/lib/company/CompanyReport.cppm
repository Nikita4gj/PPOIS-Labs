module;

#include <string>
#include <vector>

export module lab2.company.CompanyReport;

import lab2.warehouse.Warehouse;
import lab2.finance.Accounting;
import lab2.sales.OrderDesk;
import lab2.common.Money;
import lab2.common.Date;

export namespace lab2::company {
    //* Снимок показателей на дату: после создания не меняется, даже если компания работает дальше
    class CompanyReport
    {
        public:
            //* Создание и копирование

            CompanyReport(common::Date date, const sales::OrderDesk& sales, const finance::Accounting& accounting,
                          const warehouse::Warehouse& warehouse);

            //* Доступ

            [[nodiscard]] common::Date  date   () const noexcept { return date_; }
            [[nodiscard]] common::Money profit () const noexcept { return profit_; }

            //* Методы

            [[nodiscard]] common::Money net_profit   () const;
            [[nodiscard]] bool          has_warnings () const noexcept;
            [[nodiscard]] std::string   to_text      () const;

        private:
            //* Поля

            common::Date             date_;
            common::Money            income_;
            common::Money            expenses_;
            common::Money            profit_;
            common::Money            profit_tax_;
            common::Money            receivable_;
            common::Money            stock_value_;
            int                      closed_orders_;
            int                      orders_in_work_;
            int                      overdue_invoices_;
            std::vector<std::string> expiring_batches_;
    };
}
