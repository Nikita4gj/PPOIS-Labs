#include <exception>
#include <iostream>

import lab1.console;
import lab1.menus;

namespace cli = lab1::cli;

int main()
{
    try
    {
        cli::Console console(std::cin, std::cout);

        console.run_menu("Лабораторная №1", {
            { "Вектор",    [&] { cli::run_vector_menu(console); }     },
            { "Многочлен", [&] { cli::run_polynomial_menu(console); } }
        }, "Выход");
    }
    catch(const cli::EndOfInputError&)
    {
        std::cout << "\nВвод закончился, программа завершает работу\n";
    }
    catch(const std::exception& error)
    {
        std::cerr << "Программа остановлена: " << error.what() << '\n';
        return 1;
    }
}
