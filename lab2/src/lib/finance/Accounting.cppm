module;

#include <string>
#include <vector>

export module lab2.finance.Accounting;

import lab2.common.DocumentNumerator;
import lab2.finance.TaxCalculator;
import lab2.finance.BankAccount;
import lab2.finance.Invoice;
import lab2.finance.Payment;
import lab2.finance.Refund;
import lab2.common.Money;
import lab2.common.Date;

export namespace lab2::finance {
    //* Все деньги компании проходят здесь: счета клиентам, оплаты, расходы, возвраты и НДС
    class Accounting
    {
        private:
            //* Методы

            [[nodiscard]] Invoice& invoice_for(const std::string& order_number);

        public:
            //* Создание и копирование

            Accounting(BankAccount account, BankAccount budget_account, TaxCalculator taxes);

            //* Доступ

            [[nodiscard]] const BankAccount&          account  () const noexcept { return account_; }
            [[nodiscard]] const std::vector<Invoice>& invoices () const noexcept { return invoices_; }
            [[nodiscard]] const std::vector<Refund>&  refunds  () const noexcept { return refunds_; }
            [[nodiscard]] common::Money               income   () const noexcept { return income_; }
            [[nodiscard]] common::Money               expenses () const noexcept { return expenses_; }
            [[nodiscard]] common::Money               vat_due  () const noexcept { return vat_due_; }

            //* Методы

            void                         issue_invoice    (const std::string& order_number, common::Money amount, common::Date due);
            [[nodiscard]] const Invoice& find_invoice     (const std::string& order_number) const;
            void                         register_payment (const std::string& order_number, common::Money amount,
                                                           PaymentMethod method, common::Date today);

            void                         ensure_can_pay   (common::Money amount) const;
            void                         pay_expense      (common::Money amount);
            void                         refund           (const std::string& return_number, common::Money amount, common::Date today);

            //* Переводит накопленный НДС в бюджет и возвращает его сумму
            common::Money                pay_vat          ();

            [[nodiscard]] common::Money  receivable       () const;
            [[nodiscard]] int            overdue_count    (common::Date today) const;
            [[nodiscard]] common::Money  profit           () const;
            [[nodiscard]] common::Money  profit_tax       () const;

        private:
            //* Поля

            BankAccount               account_;
            BankAccount               budget_account_;
            TaxCalculator             taxes_;
            std::vector<Invoice>      invoices_;
            std::vector<Refund>       refunds_;
            common::Money             income_;
            common::Money             expenses_;
            common::Money             vat_due_;
            common::DocumentNumerator invoice_numbers_;
            common::DocumentNumerator payment_numbers_;
    };
}
