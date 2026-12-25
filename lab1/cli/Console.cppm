module;

#include <string_view>
#include <functional>
#include <stdexcept>
#include <istream>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

export module lab1.console;

export namespace lab1::cli {
    //* Ввод закончился (Ctrl+D или конец файла): спрашивать больше некого, программа завершается
    class EndOfInputError final : public std::runtime_error
    {
        public:
            using std::runtime_error::runtime_error;
    };

    struct MenuItem
    {
        std::string           title;
        std::function<void()> action;
    };

    //* Задаёт вопросы и показывает меню. Про вектор и многочлен ничего не знает
    class Console
    {
        public:
            //* Создание и копирование

            Console(std::istream& in, std::ostream& out);

            //* Доступ

            std::ostream& out() noexcept;

            //* Методы

            std::string read_line(std::string_view question);
            int         read_int (std::string_view question, int min, int max);

            //* Читает значение через его operator>> и переспрашивает, пока строка не разберётся целиком
            template <typename Value>
            Value read_value(std::string_view question)
            {
                while(true)
                {
                    std::istringstream line(read_line(question));
                    Value              value{};

                    //* После значения допустимы только пробелы: иначе из «12abc» прочиталось бы 12
                    if(line >> value && (line >> std::ws).eof())
                        return value;

                    out_ << "Не получилось разобрать, попробуйте ещё раз\n";
                }
            }

            //* Показывает пункты, пока не выберут 0. Ошибки домена печатает и продолжает работу
            void run_menu(const std::string& title, const std::vector<MenuItem>& items, const std::string& exit_title = "Назад");

        private:
            //* Поля

            //* Потоки создаёт вызывающий, они живут дольше консоли
            std::istream& in_;
            std::ostream& out_;
    };
}
