module;

#include <string_view>
#include <format>
#include <string>

module lab2.errors.Errors;

namespace lab2::errors {
    InsufficientStockError::InsufficientStockError(std::string_view what_is_missing, int requested, int available)
        : PharmaError(std::format("Не хватает товара «{}»: нужно {} уп., доступно {} уп.", what_is_missing, requested, available)),
          requested_(requested),
          available_(available)
    {}

    void require(bool condition, std::string_view message)
    {
        if(!condition)
            throw InvalidValueError(std::string(message));
    }
}
