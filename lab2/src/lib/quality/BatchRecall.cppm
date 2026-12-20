module;

#include <cstdint>
#include <string>

export module lab2.quality.BatchRecall;

import lab2.common.Quantity;
import lab2.common.Date;

export namespace lab2::quality {
    enum class RecallSeverity : std::uint8_t
    { minor, serious, critical };

    //* Отзыв партии: следит, сколько проданных упаковок вернули и не вышел ли срок
    class BatchRecall
    {
        public:
            //* Создание и копирование

            BatchRecall(std::string batch_number, std::string reason, RecallSeverity severity,
                        common::Date announced, common::Quantity sold);

            //* Доступ

            [[nodiscard]] const std::string& batch_number () const noexcept { return batch_number_; }
            [[nodiscard]] const std::string& reason       () const noexcept { return reason_; }

            //* Методы

            [[nodiscard]] common::Date     deadline                () const;
            [[nodiscard]] common::Quantity remaining               () const;
            void                           register_recovered      (common::Quantity quantity);
            [[nodiscard]] bool             is_completed            () const;
            [[nodiscard]] bool             is_overdue              (common::Date today) const;
            [[nodiscard]] bool             requires_public_warning () const noexcept;

        private:
            //* Поля

            std::string      batch_number_;
            std::string      reason_;
            RecallSeverity   severity_;
            common::Date     announced_;
            common::Quantity sold_;
            common::Quantity recovered_;
    };
}
