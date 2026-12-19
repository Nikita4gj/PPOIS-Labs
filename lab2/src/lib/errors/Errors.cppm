module;

#include <string_view>
#include <stdexcept>

export module lab2.errors.Errors;

export namespace lab2::errors {
    //* Общий предок всех ошибок домена: меню ловит его одним catch
    class PharmaError : public std::runtime_error
    {
        public:
            using std::runtime_error::runtime_error;
    };

    //* В конструктор или метод передано недопустимое значение
    class InvalidValueError final : public PharmaError
    {
        public:
            using PharmaError::PharmaError;
    };

    //* Объекта с таким номером нет
    class NotFoundError final : public PharmaError
    {
        public:
            using PharmaError::PharmaError;
    };

    //* Объект с таким номером уже есть
    class DuplicateError final : public PharmaError
    {
        public:
            using PharmaError::PharmaError;
    };

    //* Действие запрещено в текущем состоянии объекта
    class InvalidStateError final : public PharmaError
    {
        public:
            using PharmaError::PharmaError;
    };

    //* На складе меньше упаковок, чем просят
    class InsufficientStockError final : public PharmaError
    {
        public:
            //* Создание и копирование

            InsufficientStockError(std::string_view what_is_missing, int requested, int available);

            //* Доступ

            [[nodiscard]] int requested() const noexcept { return requested_; }
            [[nodiscard]] int available() const noexcept { return available_; }

        private:
            //* Поля

            int requested_;
            int available_;
    };

    //* Срок годности партии истёк
    class ExpiredBatchError final : public PharmaError
    {
        public:
            using PharmaError::PharmaError;
    };

    //* Партия на карантине, отозвана или её сертификат не подходит
    class BatchBlockedError final : public PharmaError
    {
        public:
            using PharmaError::PharmaError;
    };

    //* Зона склада или машина не подходит препарату по условиям хранения
    class StorageConditionError final : public PharmaError
    {
        public:
            using PharmaError::PharmaError;
    };

    //* Груз не помещается в зону склада или в машину
    class CapacityError final : public PharmaError
    {
        public:
            using PharmaError::PharmaError;
    };

    //* У сотрудника нет допуска к сейфу
    class AccessDeniedError final : public PharmaError
    {
        public:
            using PharmaError::PharmaError;
    };

    //* Нет действующей лицензии у клиента или прав у водителя
    class LicenseError final : public PharmaError
    {
        public:
            using PharmaError::PharmaError;
    };

    //* С клиентом нет действующего договора
    class ContractError final : public PharmaError
    {
        public:
            using PharmaError::PharmaError;
    };

    //* Заказ не помещается в кредитный лимит клиента
    class CreditLimitError final : public PharmaError
    {
        public:
            using PharmaError::PharmaError;
    };

    //* Платёж нельзя провести: не хватает денег на счёте или неверная сумма
    class PaymentError final : public PharmaError
    {
        public:
            using PharmaError::PharmaError;
    };

    //* Возврат товара не положен по правилам
    class ReturnError final : public PharmaError
    {
        public:
            using PharmaError::PharmaError;
    };

    //* Проверка значения одной строкой: если условие ложно, бросает InvalidValueError
    void require(bool condition, std::string_view message);
}
