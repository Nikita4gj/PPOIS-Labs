module;

#include <compare>

export module lab2.common.Quantity;

export namespace lab2::common {
    //* Количество упаковок, отрицательным быть не может
    class Quantity
    {
        public:
            //* Константы

            static constexpr int MAX_PACKS = 1'000'000;

            //* Создание и копирование

            Quantity() noexcept = default;

            explicit Quantity(int packs);

            //* Доступ

            [[nodiscard]] int packs() const noexcept { return packs_; }

            //* Методы

            Quantity& operator+=(Quantity other);
            Quantity& operator-=(Quantity other);

            [[nodiscard]] bool is_zero      ()                   const noexcept;
            [[nodiscard]] int  boxes_needed (int packs_per_box)  const;

            std::strong_ordering operator<=>(const Quantity& other) const noexcept;
            bool                 operator== (const Quantity& other) const noexcept = default;

        private:
            //* Поля

            int packs_ = 0;
    };

    [[nodiscard]] Quantity operator+(Quantity first, Quantity second);
    [[nodiscard]] Quantity operator-(Quantity first, Quantity second);
}
