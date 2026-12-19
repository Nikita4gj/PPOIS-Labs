module;

#include <string>

export module lab2.common.Address;

export namespace lab2::common {
    class Address
    {
        public:
            //* Создание и копирование

            Address(std::string city, std::string street, std::string building, std::string postal_code);

            //* Доступ

            [[nodiscard]] const std::string& city() const noexcept { return city_; }

            //* Методы

            [[nodiscard]] bool        is_same_city (const Address& other) const noexcept;
            [[nodiscard]] std::string to_string    ()                     const;

            bool operator==(const Address&) const = default;

        private:
            //* Поля

            std::string city_;
            std::string street_;
            std::string building_;
            std::string postal_code_;
    };
}
