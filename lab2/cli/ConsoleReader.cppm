module;

#include <stdexcept>
#include <iosfwd>
#include <string>

export module lab2.cli.ConsoleReader;

import lab2.common.Quantity;
import lab2.common.Money;

export namespace lab2::cli {
    //* Ввод закончился (Ctrl+D или конец файла): спрашивать дальше некого, меню завершается
    class EndOfInputError final : public std::runtime_error
    {
        public:
            using std::runtime_error::runtime_error;
    };

    //* Задаёт вопросы и повторяет их, пока ответ не подойдёт
    class ConsoleReader
    {
        public:
            //* Создание и копирование

            ConsoleReader(std::istream& in, std::ostream& out);

            //* Методы

            [[nodiscard]] std::string      read_line     (const std::string& question);
            [[nodiscard]] int              read_int      (const std::string& question, int min, int max);
            [[nodiscard]] common::Quantity read_quantity (const std::string& question);
            [[nodiscard]] common::Money    read_money    (const std::string& question);

        private:
            //* Поля

            //* Потоки создаёт вызывающий (main или тест), они живут дольше меню
            std::istream& in_;
            std::ostream& out_;
    };
}
