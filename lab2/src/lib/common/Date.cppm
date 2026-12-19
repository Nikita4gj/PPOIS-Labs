module;

#include <compare>
#include <string>

export module lab2.common.Date;

export namespace lab2::common {
    //* Календарная дата. Внутри номер дня, а не год-месяц-день: такие даты просто сравнивать и вычитать
    class Date
    {
        private:
            //* Методы

            explicit Date(int day_number) noexcept : day_number_(day_number) {}

        public:
            //* Создание и копирование

            Date(int year, unsigned month, unsigned day);

            //* Методы

            [[nodiscard]] Date        plus_days  (int days)   const noexcept;

            //* Отрицательный результат, если other раньше
            [[nodiscard]] int         days_until (Date other) const noexcept;
            [[nodiscard]] std::string to_string  ()           const;

            std::strong_ordering operator<=>(const Date& other) const noexcept;
            bool                 operator== (const Date& other) const noexcept = default;

        private:
            //* Поля

            //* Дней от 01.01.1970
            int day_number_;
    };
}
