export module lab2.sales.OrderItem;

import lab2.common.Quantity;
import lab2.catalog.Drug;
import lab2.common.Money;

export namespace lab2::sales {
    //* Позиция заказа: препарат, количество и цена, зафиксированная в момент добавления
    class OrderItem
    {
        public:
            //* Создание и копирование

            OrderItem(const catalog::Drug& drug, common::Quantity quantity, common::Money unit_price);

            //* Доступ

            [[nodiscard]] const catalog::Drug& drug             () const noexcept { return *drug_; }
            [[nodiscard]] common::Quantity     quantity         () const noexcept { return quantity_; }
            [[nodiscard]] common::Money        unit_price       () const noexcept { return unit_price_; }
            [[nodiscard]] int                  discount_percent () const noexcept { return discount_percent_; }

            //* Методы

            void                           increase        (common::Quantity quantity);
            void                           apply_discount  (int percent);

            //* Стоимость части позиции уже со скидкой
            [[nodiscard]] common::Money    cost_of         (common::Quantity quantity) const;
            [[nodiscard]] common::Money    total           () const;

            //* Сколько упаковок ещё можно вернуть
            [[nodiscard]] common::Quantity returnable      () const;
            void                           register_return (common::Quantity quantity);

        private:
            //* Поля

            //* Препаратом владеет DrugCatalog, он живёт дольше заказа.
            //* Указатель, а не ссылка: remove_item удаляет позицию из вектора, а он сдвигает остальные присваиванием
            const catalog::Drug* drug_;
            common::Quantity     quantity_;
            common::Money        unit_price_;
            int                  discount_percent_ = 0;
            common::Quantity     returned_;
    };
}
