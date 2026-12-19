module;

#include <compare>
#include <cstdint>
#include <string>

export module lab2.common.Money;

export namespace lab2::common {
    inline constexpr int FULL_PERCENT = 100;

    [[nodiscard]] bool is_percent(int value) noexcept;

    //* Деньги в целых копейках: double накапливал бы ошибку округления
    class Money
    {
        public:
            //* Константы

            static constexpr std::int64_t KOPECKS_IN_RUBLE = 100;

            //* Граница далеко от предела int64_t, поэтому сумма двух любых Money не переполняется
            static constexpr std::int64_t MAX_KOPECKS = 100'000'000'000'000;

            //* Создание и копирование

            Money() noexcept = default;

            explicit Money(std::int64_t kopecks);

            [[nodiscard]] static Money from_rubles(std::int64_t rubles, std::int64_t kopecks = 0);

            //* Доступ

            [[nodiscard]] std::int64_t kopecks() const noexcept { return kopecks_; }

            //* Методы

            Money& operator+=(Money other);
            Money& operator-=(Money other);

            [[nodiscard]] Money       times       (int count)                         const;
            [[nodiscard]] Money       part        (int numerator, int denominator)    const;
            [[nodiscard]] Money       percent     (int percent)                       const;
            [[nodiscard]] bool        is_positive ()                                  const noexcept;
            [[nodiscard]] std::string to_string   ()                                  const;

            std::strong_ordering operator<=>(const Money& other) const noexcept;
            bool                 operator== (const Money& other) const noexcept = default;

        private:
            //* Поля

            std::int64_t kopecks_ = 0;
    };

    [[nodiscard]] Money operator+(Money first, Money second);
    [[nodiscard]] Money operator-(Money first, Money second);
}
