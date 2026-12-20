module;

#include <string>

export module lab2.quality.QualityCertificate;

import lab2.common.Date;

export namespace lab2::quality {
    class QualityCertificate
    {
        public:
            //* Создание и копирование

            QualityCertificate(std::string number, std::string laboratory, std::string batch_number, common::Date valid_until);

            //* Доступ

            [[nodiscard]] const std::string& number     () const noexcept { return number_; }
            [[nodiscard]] const std::string& laboratory () const noexcept { return laboratory_; }

            //* Методы

            [[nodiscard]] bool confirms (const std::string& batch_number, common::Date today) const noexcept;

        private:
            //* Поля

            std::string  number_;
            std::string  laboratory_;
            std::string  batch_number_;
            common::Date valid_until_;
    };
}
