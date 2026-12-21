export module lab2.clients.CreditLimit;

import lab2.common.Money;

export namespace lab2::clients {
    //* Сколько клиент может быть должен. Инвариант: занятая часть не больше лимита
    class CreditLimit
    {
        public:
            //* Создание и копирование

            explicit CreditLimit(common::Money limit);

            //* Доступ

            [[nodiscard]] common::Money limit () const noexcept { return limit_; }
            [[nodiscard]] common::Money used  () const noexcept { return used_; }

            //* Методы

            [[nodiscard]] common::Money available () const;
            void                        take      (common::Money amount);
            void                        repay     (common::Money amount);
            void                        increase  (common::Money amount);

        private:
            //* Поля

            common::Money limit_;
            common::Money used_;
    };
}
