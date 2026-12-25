export module lab2.cli.demo_data;

import lab2.company.PharmaCompany;
import lab2.common.Date;

export namespace lab2::cli {
    [[nodiscard]] company::PharmaCompany make_demo_company(common::Date today);
}
