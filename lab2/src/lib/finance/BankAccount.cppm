module;

#include <string>
#include <vector>

export module lab2.finance.BankAccount;

import lab2.common.Money;

export namespace lab2::finance {
    //* Инвариант: баланс не бывает отрицательным
    class BankAccount
    {
        public:
            //* Создание и копирование

            BankAccount(std::string number, common::Money initial_balance);

            //* Доступ

            [[nodiscard]] const std::string& number  () const noexcept { return number_; }
            [[nodiscard]] common::Money      balance () const noexcept { return balance_; }

            //* Методы

            void                        deposit      (common::Money amount);
            void                        withdraw     (common::Money amount);
            void                        transfer_to  (BankAccount& recipient, common::Money amount);
            [[nodiscard]] bool          can_withdraw (common::Money amount) const noexcept;
            [[nodiscard]] common::Money turnover     () const;

        private:
            //* Поля

            std::string                number_;
            common::Money              balance_;
            std::vector<common::Money> operations_;
    };
}
