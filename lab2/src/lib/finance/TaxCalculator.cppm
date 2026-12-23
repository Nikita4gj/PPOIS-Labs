export module lab2.finance.TaxCalculator;

import lab2.common.Money;

export namespace lab2::finance {
    class TaxCalculator
    {
        public:
            //* Создание и копирование

            TaxCalculator(int vat_percent, int profit_tax_percent);

            //* Методы

            //* НДС уже сидит внутри цены, поэтому доля считается от 100 + ставка
            [[nodiscard]] common::Money vat_included_in (common::Money amount) const;

            //* С убытка налога нет
            [[nodiscard]] common::Money profit_tax      (common::Money profit) const;

        private:
            //* Поля

            int vat_percent_;
            int profit_tax_percent_;
    };
}
