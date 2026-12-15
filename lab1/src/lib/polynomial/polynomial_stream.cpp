module;

#include <system_error>
#include <string_view>
#include <charconv>
#include <optional>
#include <istream>
#include <ostream>
#include <cstddef>
#include <format>
#include <string>
#include <cmath>

module lab1.polynomial;

namespace lab1::polynomial {
    namespace {
        std::string format_sign(Polynomial::coeff_t coeff, bool is_leading = false)
        {
            if(is_leading)
                return coeff < 0 ? "-" : "";

            return coeff < 0 ? " - " : " + ";
        }

        //* Единица перед x не пишется, степень 1 тоже: x^2, 3x, 5
        std::string format_term(Polynomial::coeff_t magnitude, std::size_t power)
        {
            const std::string number = magnitude == 1 && power > 0 ? "" : std::format("{}", magnitude);

            if(power == 0)
                return number;

            if(power == 1)
                return number + "x";

            return number + std::format("x^{}", power);
        }

        //* Больше этой степени ввод не принимает: x^999999999 занял бы гигабайты памяти
        constexpr std::size_t MAX_INPUT_POWER = 10'000;

        struct Term
        {
            Polynomial::coeff_t coeff;
            std::size_t         power;
        };

        //* Функции разбора откусывают прочитанное от начала text

        void skip_spaces(std::string_view& text)
        {
            const std::size_t first_symbol = text.find_first_not_of(" \t\r");

            text.remove_prefix(first_symbol == std::string_view::npos ? text.size() : first_symbol);
        }

        bool skip_char(std::string_view& text, char expected)
        {
            if(!text.starts_with(expected))
                return false;

            text.remove_prefix(1);
            return true;
        }

        template <typename Number>
        std::optional<Number> read_number(std::string_view& text)
        {
            //* from_chars сам читает знак, inf и nan, а число в формуле начинается только с цифры
            if(text.empty() || text.front() < '0' || text.front() > '9')
                return std::nullopt;

            Number     value{};
            const auto result = std::from_chars(text.data(), text.data() + text.size(), value);

            //* Сюда попадает и 1e400: такое число не помещается в double
            if(result.ec != std::errc())
                return std::nullopt;

            text.remove_prefix(static_cast<std::size_t>(result.ptr - text.data()));
            return value;
        }

        //* Одно слагаемое без знака: 5, x, 3x, x^2, 3x^2
        std::optional<Term> read_term(std::string_view& text)
        {
            const std::optional<Polynomial::coeff_t> number = read_number<Polynomial::coeff_t>(text);

            if(!skip_char(text, 'x'))
                return number ? std::optional(Term{ .coeff = *number, .power = 0 }) : std::nullopt;

            const Polynomial::coeff_t coeff = number.value_or(1);

            if(!skip_char(text, '^'))
                return Term{ .coeff = coeff, .power = 1 };

            const std::optional<std::size_t> power = read_number<std::size_t>(text);

            if(!power || *power > MAX_INPUT_POWER)
                return std::nullopt;

            return Term{ .coeff = coeff, .power = *power };
        }

        //* Прибавляет слагаемое. false, если коэффициент не помещается в double: x + x это 2x,
        //* поэтому одинаковые степени складываются и могут переполниться
        bool add_term(Polynomial& polynomial, const Term& term, bool is_negative)
        {
            const Polynomial::coeff_t sum = polynomial[term.power] + (is_negative ? -term.coeff : term.coeff);

            if(!std::isfinite(sum))
                return false;

            polynomial[term.power] = sum;
            return true;
        }

        //* Вся строка целиком: слагаемые через + и -, знак перед первым не обязателен
        std::optional<Polynomial> parse_formula(std::string_view text)
        {
            Polynomial polynomial;

            skip_spaces(text);
            bool is_negative = skip_char(text, '-');

            while(true)
            {
                skip_spaces(text);
                const std::optional<Term> term = read_term(text);

                if(!term || !add_term(polynomial, *term, is_negative))
                    return std::nullopt;

                skip_spaces(text);

                if(text.empty())
                    return polynomial;

                is_negative = skip_char(text, '-');

                if(!is_negative && !skip_char(text, '+'))
                    return std::nullopt;
            }
        }
    }

    std::ostream& operator<<(std::ostream& out, const Polynomial& polynomial)
    {
        if(polynomial.degree() < 0)
            return out << '0';

        const auto degree = static_cast<std::size_t>(polynomial.degree());
        std::string formula;

        //* power-- > 0: сравнивается старое значение, поэтому беззнаковый счётчик доходит до 0 и не уходит ниже
        for(std::size_t power = degree + 1; power-- > 0;)
        {
            const Polynomial::coeff_t coeff = polynomial[power];

            if(coeff != 0)
                formula += format_sign(coeff, power == degree) + format_term(std::abs(coeff), power);
        }

        return out << formula;
    }

    std::istream& operator>>(std::istream& in, Polynomial& polynomial)
    {
        std::string line;

        if(!std::getline(in >> std::ws, line))
            return in;

        const std::optional<Polynomial> parsed = parse_formula(line);

        if(parsed)
            polynomial = *parsed;
        else
            in.setstate(std::ios::failbit);

        return in;
    }
}
