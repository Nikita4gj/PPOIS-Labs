module;

#include <initializer_list>
#include <type_traits>
#include <concepts>
#include <cstddef>
#include <utility>
#include <iosfwd>
#include <limits>
#include <vector>
#include <cmath>
#include <span>

export module lab1.polynomial;

//* Операция над двумя коэффициентами, результат которой снова коэффициент
template <typename Op, typename T>
concept CoeffBinaryOp = std::regular_invocable<Op, T, T> &&
    std::is_convertible_v<std::invoke_result_t<Op, T, T>, T>;

export namespace lab1::polynomial {
    //* Многочлен от одной переменной с вещественными коэффициентами.
    //* Коэффициенты конечны, старший никогда не ноль, у нулевого многочлена их нет совсем.
    //* Если результат не помещается в double, бросается std::overflow_error, а операнды остаются прежними
    class Polynomial
    {
        public:
            //* Типы

            using coeff_t = double;

        private:
            //* Методы

            //* Отрезает нули с конца: последний элемент хранилища никогда не ноль
            void normalize_() noexcept;

            //* Складывает коэффициенты при одинаковых степенях операцией operation.
            //* Годится только для операций, где operation(x, 0) == x: хвост длинного левого операнда не меняется
            template <CoeffBinaryOp<coeff_t> Op>
            Polynomial& combine_with_(const Polynomial& other, Op&& operation);

            //* Деление столбиком: first это частное, second остаток
            std::pair<Polynomial, Polynomial> divide_(const Polynomial& divider) const;

            inline static constexpr auto is_zero_   = [](coeff_t coeff) { return coeff == 0; };
            inline static constexpr auto is_finite_ = [](coeff_t coeff) { return std::isfinite(coeff); };

        public:
            static_assert(std::numeric_limits<coeff_t>::has_infinity,
                          "degree() of a zero polynomial returns minus infinity");

            //* Коэффициент для записи: p[i] = value. Обычная ссылка пропустила бы NaN и старшие нули
            //* и повисла бы, когда вектор перевыделит память. Прокси хранит многочлен и индекс
            //* и не должен жить дольше многочлена
            class CoeffProxy
            {
                private:
                    explicit CoeffProxy(Polynomial& poly, const std::size_t indx);

                public:
                    friend class Polynomial;

                    operator coeff_t() const noexcept;

                    CoeffProxy& operator= (coeff_t new_coeff);
                    CoeffProxy& operator= (const CoeffProxy& other);
                    CoeffProxy& operator+=(coeff_t value);
                    CoeffProxy& operator-=(coeff_t value);

                private:
                    Polynomial& poly_;
                    const std::size_t indx_;
            };

            //* Создание и копирование

            Polynomial           () noexcept         = default;

            //* Коэффициенты по убыванию степени, как на бумаге: {1, 0, -2} это x^2 - 2
            explicit Polynomial  (const std::span<const coeff_t> coefficients);
            explicit Polynomial  (std::initializer_list<coeff_t> coefficients);

            Polynomial           (const Polynomial&) = default;
            Polynomial& operator=(const Polynomial&) = default;
            Polynomial           (Polynomial&&)      = default;
            Polynomial& operator=(Polynomial&&)      = default;

            ~Polynomial()                            = default;

            //* Доступ

            CoeffProxy  operator[](std::size_t indx) noexcept;
            coeff_t     operator[](std::size_t indx) const noexcept;

            //* Методы

            //* Номер старшего ненулевого коэффициента, у нулевого многочлена минус бесконечность,
            //* поэтому тип вещественный
            coeff_t     degree    () const noexcept;

            //* Значение в точке x по схеме Горнера: n умножений и n сложений, O(n)
            coeff_t     operator()(coeff_t x) const;

            //* Сумма, O(max(n, m))
            Polynomial& operator+=(const Polynomial& other);

            //* Разность, O(max(n, m))
            Polynomial& operator-=(const Polynomial& other);

            //* Произведение, O(n * m)
            Polynomial& operator*=(const Polynomial& other);

            //* Частное от деления столбиком. Нулевой делитель: std::invalid_argument
            Polynomial& operator/=(const Polynomial& other);

            //* Остаток от деления столбиком. Нулевой делитель: std::invalid_argument
            Polynomial& operator%=(const Polynomial& other);

            //* Сравнивает векторы целиком. Это верно, потому что старших нулей в них не бывает
            bool        operator==(const Polynomial& other) const = default;

        private:
            //* Поля

            //* По возрастанию степени: индекс равен степени при x
            std::vector<coeff_t> coefficients_;
    };

    Polynomial operator+(const Polynomial& first, const Polynomial& second);
    Polynomial operator-(const Polynomial& first, const Polynomial& second);
    Polynomial operator*(const Polynomial& first, const Polynomial& second);
    Polynomial operator/(const Polynomial& first, const Polynomial& second);
    Polynomial operator%(const Polynomial& first, const Polynomial& second);

    //* Читает строку с формулой: 2x^2 - x + 5. При ошибке failbit, многочлен прежний
    std::istream& operator>>(std::istream& in,        Polynomial& polynomial);
    //* Пишет формулу так, что она читается обратно без потерь
    std::ostream& operator<<(std::ostream& out, const Polynomial& polynomial);
}
