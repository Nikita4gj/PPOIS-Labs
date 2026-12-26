module;

#include <utility>
#include <string>

module lab2.quality.QualityCertificate;

import lab2.errors.Errors;
import lab2.common.Date;

namespace lab2::quality {
    QualityCertificate::QualityCertificate(std::string number, std::string laboratory, std::string batch_number, common::Date valid_until)
        : number_(std::move(number)),
          laboratory_(std::move(laboratory)),
          batch_number_(std::move(batch_number)),
          valid_until_(valid_until)
    {
        errors::require(!number_.empty() && !laboratory_.empty(), "У сертификата должны быть номер и лаборатория");
        errors::require(!batch_number_.empty(), "Сертификат выдаётся на конкретную партию");
    }

    bool QualityCertificate::confirms(const std::string& batch_number, common::Date today) const noexcept
    {
        return batch_number_ == batch_number && today <= valid_until_;
    }
}
