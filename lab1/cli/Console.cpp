module;

#include <string_view>
#include <exception>
#include <cstddef>
#include <istream>
#include <ostream>
#include <string>
#include <vector>

module lab1.console;

namespace lab1::cli {
    Console::Console(std::istream& in, std::ostream& out) : in_(in), out_(out)
    {}

    std::ostream& Console::out() noexcept
    {
        return out_;
    }

    std::string Console::read_line(std::string_view question)
    {
        out_ << question << ": " << std::flush;

        std::string line;

        if(!std::getline(in_, line))
            throw EndOfInputError("Ввод закончился");

        return line;
    }

    int Console::read_int(std::string_view question, int min, int max)
    {
        while(true)
        {
            const int value = read_value<int>(question);

            if(value >= min && value <= max)
                return value;

            out_ << "Нужно целое число от " << min << " до " << max << '\n';
        }
    }

    void Console::run_menu(const std::string& title, const std::vector<MenuItem>& items, const std::string& exit_title)
    {
        while(true)
        {
            out_ << "\n=== " << title << " ===\n";

            for(std::size_t i = 0; i < items.size(); ++i)
                out_ << i + 1 << ". " << items[i].title << '\n';

            out_ << "0. " << exit_title << '\n';

            const int choice = read_int("Выбор", 0, static_cast<int>(items.size()));

            if(choice == 0)
                return;

            try
            {
                items[static_cast<std::size_t>(choice - 1)].action();
            }
            catch(const EndOfInputError&)
            {
                throw;
            }
            catch(const std::exception& error)
            {
                out_ << "Ошибка: " << error.what() << '\n';
            }
        }
    }
}
