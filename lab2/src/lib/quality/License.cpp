module;

#include <utility>
#include <format>
#include <string>

module lab2.quality.License;

import lab2.common.DatePeriod;
import lab2.errors.Errors;
import lab2.catalog.Drug;
import lab2.common.Date;

namespace lab2::quality {
    License::License(std::string number, catalog::LicenseKind kind, common::DatePeriod validity)
        : number_(std::move(number)),
          kind_(kind),
          validity_(validity)
    {
        errors::require(!number_.empty(), "У лицензии должен быть номер");
    }

    bool License::covers(catalog::LicenseKind kind, common::Date today) const noexcept
    {
        return kind_ == kind && !is_suspended_ && validity_.contains(today);
    }

    void License::suspend()
    {
        if(is_suspended_)
            throw errors::InvalidStateError(std::format("Лицензия {} уже приостановлена", number_));

        is_suspended_ = true;
    }

    void License::restore()
    {
        if(!is_suspended_)
            throw errors::InvalidStateError(std::format("Лицензия {} не приостановлена", number_));

        is_suspended_ = false;
    }

    void License::prolong(int days)
    {
        validity_.prolong(days);
    }
}
