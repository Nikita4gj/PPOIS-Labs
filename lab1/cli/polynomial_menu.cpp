module;

#include <string_view>
#include <cstddef>
#include <ostream>
#include <string>
#include <vector>

module lab1.menus;

import lab1.console;
import lab1.polynomial;

namespace lab1::cli {
    namespace {
        using lab1::polynomial::Polynomial;

        //* Больше этой степени меню не предлагает: вывод такого многочлена уже не прочитать
        constexpr int MAX_POWER = 1000;

        constexpr std::string_view POLYNOMIAL_QUESTION = "Многочлен, например 2x^2 - x + 5";

        void print_polynomial(std::ostream& out, const std::string& name, const Polynomial& polynomial)
        {
            out << name << " = " << polynomial << ", степень " << polynomial.degree() << '\n';
        }

        std::size_t read_power(Console& console)
        {
            return static_cast<std::size_t>(console.read_int("Степень x", 0, MAX_POWER));
        }

        void print_coefficient(Console& console, const Polynomial& polynomial)
        {
            const std::size_t power = read_power(console);

            console.out() << "Коэффициент при x^" << power << ": " << polynomial[power] << '\n';
        }

        void print_value(Console& console, const Polynomial& polynomial)
        {
            const double x     = console.read_value<double>("x");
            const double value = polynomial(x);

            console.out() << "P(" << x << ") = " << value << '\n';
        }

        void change_coefficient(Console& console, Polynomial& polynomial)
        {
            const std::size_t power = read_power(console);

            polynomial[power] = console.read_value<double>("Новый коэффициент");
            print_polynomial(console.out(), "P", polynomial);
        }

        void print_quotient(std::ostream& out, const Polynomial& first, const Polynomial& second)
        {
            print_polynomial(out, "Частное P / Q", first / second);
            print_polynomial(out, "Остаток P % Q", first % second);
        }
    }

    void run_polynomial_menu(Console& console)
    {
        std::ostream& out = console.out();

        Polynomial first {1, 0, -1};
        Polynomial second{1, 1};

        console.run_menu("Многочлен", {
            { "Показать P и Q",          [&] { print_polynomial(out, "P", first); print_polynomial(out, "Q", second); } },
            { "Ввести P",                [&] { first  = console.read_value<Polynomial>(POLYNOMIAL_QUESTION); } },
            { "Ввести Q",                [&] { second = console.read_value<Polynomial>(POLYNOMIAL_QUESTION); } },
            { "Коэффициент P",           [&] { print_coefficient(console, first); } },
            { "Изменить коэффициент P",  [&] { change_coefficient(console, first); } },
            { "Значение P в точке",      [&] { print_value(console, first); } },
            { "P + Q",                   [&] { print_polynomial(out, "P + Q", first + second); } },
            { "P - Q",                   [&] { print_polynomial(out, "P - Q", first - second); } },
            { "P * Q",                   [&] { print_polynomial(out, "P * Q", first * second); } },
            { "P / Q и остаток",         [&] { print_quotient(out, first, second); } },
            { "Сравнить P и Q",          [&] { out << (first == second ? "P и Q равны\n" : "P и Q не равны\n"); } }
        });
    }
}
