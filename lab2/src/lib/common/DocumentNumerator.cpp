module;

#include <utility>
#include <format>
#include <string>

module lab2.common.DocumentNumerator;

import lab2.errors.Errors;

namespace lab2::common {
    DocumentNumerator::DocumentNumerator(std::string prefix) : prefix_(std::move(prefix))
    {
        errors::require(!prefix_.empty(), "Префикс номера документа не должен быть пустым");
    }

    std::string DocumentNumerator::next()
    {
        ++issued_count_;
        return std::format("{}-{}", prefix_, issued_count_);
    }
}
