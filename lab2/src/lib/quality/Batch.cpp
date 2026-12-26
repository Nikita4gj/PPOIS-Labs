module;

#include <utility>
#include <format>
#include <string>

module lab2.quality.Batch;

import lab2.quality.QualityCertificate;
import lab2.common.DatePeriod;
import lab2.errors.Errors;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.common.Date;

namespace lab2::quality {
    Batch::Batch(std::string number, const catalog::Drug& drug, common::DatePeriod shelf_life, common::Money purchase_price)
        : number_(std::move(number)),
          drug_(&drug),
          shelf_life_(shelf_life),
          purchase_price_(purchase_price)
    {
        errors::require(!number_.empty(), "У партии должен быть номер");
        errors::require(purchase_price.is_positive(), "Закупочная цена должна быть больше нуля");
        errors::require(drug.manufacturer().has_valid_gmp(shelf_life.from()), "В день выпуска партии у производителя не было сертификата GMP");
    }

    void Batch::release(const QualityCertificate& certificate, common::Date today)
    {
        if(status_ != BatchStatus::quarantine)
            throw errors::InvalidStateError(std::format("Партия {} уже не на карантине", number_));

        if(!certificate.confirms(number_, today))
            throw errors::BatchBlockedError(std::format("Сертификат {} не подтверждает партию {}", certificate.number(), number_));

        status_ = BatchStatus::released;
    }

    void Batch::recall()
    {
        if(status_ == BatchStatus::recalled)
            throw errors::InvalidStateError(std::format("Партия {} уже отозвана", number_));

        status_ = BatchStatus::recalled;
    }

    bool Batch::is_expired(common::Date today) const noexcept
    {
        return today > shelf_life_.to();
    }

    bool Batch::is_sellable(common::Date today) const noexcept
    {
        return status_ == BatchStatus::released && !is_expired(today);
    }

    void Batch::ensure_sellable(common::Date today) const
    {
        if(status_ != BatchStatus::released)
            throw errors::BatchBlockedError(std::format("Партия {} на карантине или отозвана", number_));

        if(is_expired(today))
            throw errors::ExpiredBatchError(std::format("Срок годности партии {} истёк {}", number_, shelf_life_.to().to_string()));
    }
}
