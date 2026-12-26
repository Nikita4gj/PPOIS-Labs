module lab2.finance.TaxCalculator;

import lab2.errors.Errors;
import lab2.common.Money;

namespace lab2::finance {
    TaxCalculator::TaxCalculator(int vat_percent, int profit_tax_percent)
        : vat_percent_(vat_percent),
          profit_tax_percent_(profit_tax_percent)
    {
        errors::require(common::is_percent(vat_percent), "Ставка НДС должна быть от 0 до 100 процентов");
        errors::require(common::is_percent(profit_tax_percent), "Ставка налога должна быть от 0 до 100 процентов");
    }

    common::Money TaxCalculator::vat_included_in(common::Money amount) const
    {
        return amount.part(vat_percent_, common::FULL_PERCENT + vat_percent_);
    }

    common::Money TaxCalculator::profit_tax(common::Money profit) const
    {
        return profit.is_positive() ? profit.percent(profit_tax_percent_) : common::Money();
    }
}
