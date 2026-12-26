module;

#include <string_view>
#include <algorithm>
#include <cstddef>
#include <utility>
#include <string>

module lab2.common.ContactInfo;

import lab2.errors.Errors;

namespace lab2::common {
    namespace {
        //* Границы из E.164: международный номер без плюса содержит не больше 15 цифр
        constexpr std::size_t MIN_PHONE_DIGITS     = 7;
        constexpr std::size_t MAX_PHONE_DIGITS     = 15;
        constexpr std::size_t VISIBLE_PHONE_DIGITS = 4;

        bool is_digit(char symbol) noexcept
        {
            return symbol >= '0' && symbol <= '9';
        }
    }

    bool ContactInfo::is_valid_phone(std::string_view phone) noexcept
    {
        if(!phone.starts_with('+'))
            return false;

        const std::string_view digits = phone.substr(1);

        if(digits.size() < MIN_PHONE_DIGITS || digits.size() > MAX_PHONE_DIGITS)
            return false;

        return std::ranges::all_of(digits, is_digit);
    }

    bool ContactInfo::is_valid_email(std::string_view email) noexcept
    {
        const std::size_t at_position = email.find('@');

        if(at_position == 0 || at_position == std::string_view::npos)
            return false;

        const std::size_t dot_position = email.find('.', at_position);

        return dot_position != std::string_view::npos && dot_position > at_position + 1 && !email.ends_with('.');
    }

    ContactInfo::ContactInfo(std::string person, std::string phone, std::string email)
        : person_(std::move(person)),
          phone_(std::move(phone)),
          email_(std::move(email))
    {
        errors::require(!person_.empty(), "Нужно указать контактное лицо");
        errors::require(is_valid_phone(phone_), "Телефон должен начинаться с + и содержать от 7 до 15 цифр");
        errors::require(is_valid_email(email_), "Почта должна иметь вид имя@домен.зона");
    }

    void ContactInfo::change_phone(std::string new_phone)
    {
        errors::require(is_valid_phone(new_phone), "Телефон должен начинаться с + и содержать от 7 до 15 цифр");

        phone_ = std::move(new_phone);
    }

    std::string ContactInfo::masked_phone() const
    {
        const std::size_t hidden_count = phone_.size() - VISIBLE_PHONE_DIGITS;

        return std::string(hidden_count, '*') + phone_.substr(hidden_count);
    }
}
