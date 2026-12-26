module;

#include <utility>

module lab2.warehouse.StockItem;

import lab2.common.Quantity;
import lab2.errors.Errors;
import lab2.quality.Batch;

namespace lab2::warehouse {
    StockItem::StockItem(quality::Batch batch, common::Quantity on_hand)
        : batch_(std::move(batch)),
          on_hand_(on_hand)
    {}

    common::Quantity StockItem::available() const
    {
        return on_hand_ - reserved_;
    }

    void StockItem::reserve(common::Quantity quantity)
    {
        if(quantity > available())
            throw errors::InsufficientStockError(batch_.number(), quantity.packs(), available().packs());

        reserved_ += quantity;
    }

    void StockItem::release(common::Quantity quantity)
    {
        errors::require(quantity <= reserved_, "Нельзя снять с резерва больше, чем зарезервировано");

        reserved_ -= quantity;
    }

    void StockItem::ship(common::Quantity quantity)
    {
        release(quantity);

        on_hand_ -= quantity;
    }

    common::Quantity StockItem::write_off_free()
    {
        const common::Quantity written_off = available();
        on_hand_ -= written_off;

        return written_off;
    }

    void StockItem::correct_to(common::Quantity counted)
    {
        if(counted < reserved_)
            throw errors::InsufficientStockError(batch_.number(), reserved_.packs(), counted.packs());

        on_hand_ = counted;
    }

    void StockItem::recall_batch()
    {
        batch_.recall();
    }
}
