module;

#include <string>

export module lab2.common.DocumentNumerator;

export namespace lab2::common {
    //* Выдаёт номера документов подряд: ЗК-1, ЗК-2, ...
    class DocumentNumerator
    {
        public:
            //* Создание и копирование

            explicit DocumentNumerator(std::string prefix);

            //* Методы

            [[nodiscard]] std::string next();

        private:
            //* Поля

            std::string prefix_;
            int         issued_count_ = 0;
    };
}
