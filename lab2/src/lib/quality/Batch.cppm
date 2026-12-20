module;

#include <cstdint>
#include <string>

export module lab2.quality.Batch;

import lab2.quality.QualityCertificate;
import lab2.common.DatePeriod;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.common.Date;

export namespace lab2::quality {
    enum class BatchStatus : std::uint8_t
    { quarantine, released, recalled };

    //* Партия одного препарата. Новая партия на карантине, пока её не подтвердит сертификат
    class Batch
    {
        public:
            //* Создание и копирование

            Batch(std::string number, const catalog::Drug& drug, common::DatePeriod shelf_life, common::Money purchase_price);

            //* Доступ

            [[nodiscard]] const std::string&   number         () const noexcept { return number_; }
            [[nodiscard]] const catalog::Drug& drug           () const noexcept { return *drug_; }
            [[nodiscard]] common::Date         expires_on     () const noexcept { return shelf_life_.to(); }
            [[nodiscard]] common::Money        purchase_price () const noexcept { return purchase_price_; }
            [[nodiscard]] BatchStatus          status         () const noexcept { return status_; }

            //* Методы

            void               release         (const QualityCertificate& certificate, common::Date today);
            void               recall          ();
            [[nodiscard]] bool is_expired      (common::Date today) const noexcept;
            [[nodiscard]] bool is_sellable     (common::Date today) const noexcept;
            void               ensure_sellable (common::Date today) const;

        private:
            //* Поля

            std::string          number_;

            //* Препаратом владеет DrugCatalog, он живёт дольше любой партии.
            //* Указатель, а не ссылка: со ссылкой партию нельзя было бы присвоить
            const catalog::Drug* drug_;
            common::DatePeriod   shelf_life_;
            common::Money        purchase_price_;
            BatchStatus          status_ = BatchStatus::quarantine;
    };
}
