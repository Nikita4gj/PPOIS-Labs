module;

#include <system_error>
#include <charconv>
#include <istream>
#include <ostream>
#include <string>

module lab2.cli.ConsoleReader;

import lab2.common.Quantity;
import lab2.common.Money;

namespace lab2::cli {
    ConsoleReader::ConsoleReader(std::istream& in, std::ostream& out) : in_(in), out_(out)
    {}

    std::string ConsoleReader::read_line(const std::string& question)
    {
        out_ << question << ": " << std::flush;

        std::string line;

        if(!std::getline(in_, line))
            throw EndOfInputError("Ввод закончился");

        return line;
    }

    int ConsoleReader::read_int(const std::string& question, int min, int max)
    {
        while(true)
        {
            const std::string line = read_line(question);
            const char* const end  = line.data() + line.size();

            int value = 0;

            //* from_chars, а не stoi: не бросает исключений, и видно, что разобрана вся строка, а не только «12» из «12abc»
            const auto result = std::from_chars(line.data(), end, value);

            if(result.ec == std::errc() && result.ptr == end && value >= min && value <= max)
                return value;

            out_ << "Нужно целое число от " << min << " до " << max << '\n';
        }
    }

    common::Quantity ConsoleReader::read_quantity(const std::string& question)
    {
        return common::Quantity(read_int(question, 1, common::Quantity::MAX_PACKS));
    }

    common::Money ConsoleReader::read_money(const std::string& question)
    {
        constexpr int max_rubles   = 1'000'000;
        constexpr int max_kopecks = 99;

        const int rubles  = read_int(question + ", рубли", 0, max_rubles);
        const int kopecks = read_int(question + ", копейки", 0, max_kopecks);

        return common::Money::from_rubles(rubles, kopecks);
    }
}
