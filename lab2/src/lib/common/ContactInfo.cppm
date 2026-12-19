module;

#include <string_view>
#include <string>

export module lab2.common.ContactInfo;

export namespace lab2::common {
    class ContactInfo
    {
        private:
            //* Методы

            [[nodiscard]] static bool is_valid_phone (std::string_view phone) noexcept;
            [[nodiscard]] static bool is_valid_email (std::string_view email) noexcept;

        public:
            //* Создание и копирование

            ContactInfo(std::string person, std::string phone, std::string email);

            //* Доступ

            [[nodiscard]] const std::string& person () const noexcept { return person_; }
            [[nodiscard]] const std::string& phone  () const noexcept { return phone_; }
            [[nodiscard]] const std::string& email  () const noexcept { return email_; }

            //* Методы

            void                      change_phone (std::string new_phone);

            //* Для отчётов: видны только последние цифры номера
            [[nodiscard]] std::string masked_phone () const;

        private:
            //* Поля

            std::string person_;
            std::string phone_;
            std::string email_;
    };
}
