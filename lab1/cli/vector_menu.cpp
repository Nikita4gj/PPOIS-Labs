module;

#include <string_view>
#include <ostream>
#include <string>
#include <vector>

module lab1.menus;

import lab1.console;
import lab1.vector;

namespace lab1::cli {
    namespace {
        using lab1::vector::Vector;

        constexpr std::string_view VECTOR_QUESTION = "Вектор, конец (x, y, z) или начало и конец (x, y, z) (x, y, z)";

        void print_vector(std::ostream& out, const std::string& name, const Vector& vector)
        {
            //* До вывода: length() может бросить, и на экране осталась бы половина строки
            const double length = vector.length();

            out << name << " = " << vector << ", длина " << length << '\n';
        }

        void print_cosine(std::ostream& out, const Vector& first, const Vector& second)
        {
            const double cosine = first.cos(second);

            out << "cos = " << cosine << '\n';
        }

        void print_comparison(std::ostream& out, const Vector& first, const Vector& second)
        {
            out << (first == second ? "A и B равны: совпадают все координаты\n" : "A и B не равны\n");

            if(first < second)
                out << "По длине A < B\n";
            else if(first > second)
                out << "По длине A > B\n";
            else
                out << "По длине A и B одинаковые\n";
        }
    }

    void run_vector_menu(Console& console)
    {
        std::ostream& out = console.out();

        Vector first (1, 0, 0);
        Vector second(0, 1, 0);

        console.run_menu("Вектор", {
            { "Показать A и B",                 [&] { print_vector(out, "A", first); print_vector(out, "B", second); } },
            { "Ввести A",                       [&] { first  = console.read_value<Vector>(VECTOR_QUESTION); } },
            { "Ввести B",                       [&] { second = console.read_value<Vector>(VECTOR_QUESTION); } },
            { "A + B",                          [&] { print_vector(out, "A + B", first + second); } },
            { "A - B",                          [&] { print_vector(out, "A - B", first - second); } },
            { "Векторное произведение A * B",   [&] { print_vector(out, "A * B", first * second); } },
            { "A * число",                      [&] { print_vector(out, "A * k", first * console.read_value<double>("Число")); } },
            { "A / число",                      [&] { print_vector(out, "A / k", first / console.read_value<double>("Число")); } },
            { "Косинус угла между A и B",       [&] { print_cosine(out, first, second); } },
            { "Сравнить A и B",                 [&] { print_comparison(out, first, second); } }
        });
    }
}
