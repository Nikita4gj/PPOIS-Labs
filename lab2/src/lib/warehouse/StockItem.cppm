export module lab2.warehouse.StockItem;

import lab2.common.Quantity;
import lab2.quality.Batch;

export namespace lab2::warehouse {
    //* Партия на полке. Инвариант: зарезервировано не больше, чем лежит
    class StockItem
    {
        public:
            //* Создание и копирование

            StockItem(quality::Batch batch, common::Quantity on_hand);

            //* Доступ

            [[nodiscard]] const quality::Batch& batch    () const noexcept { return batch_; }
            [[nodiscard]] common::Quantity      on_hand  () const noexcept { return on_hand_; }
            [[nodiscard]] common::Quantity      reserved () const noexcept { return reserved_; }

            //* Методы

            [[nodiscard]] common::Quantity available      () const;
            void                           reserve        (common::Quantity quantity);
            void                           release        (common::Quantity quantity);

            //* Отгружается только то, что раньше зарезервировано
            void                           ship           (common::Quantity quantity);

            //* Убирает всё незарезервированное и возвращает, сколько убрали
            common::Quantity               write_off_free ();
            void                           correct_to     (common::Quantity counted);
            void                           recall_batch   ();

        private:
            //* Поля

            quality::Batch   batch_;
            common::Quantity on_hand_;
            common::Quantity reserved_;
    };
}
