module;

#include <memory>
#include <string>

export module lab2.test_data;

import lab2.quality.QualityCertificate;
import lab2.company.PharmaCompany;
import lab2.catalog.Manufacturer;
import lab2.warehouse.Warehouse;
import lab2.catalog.DosageForm;
import lab2.common.ContactInfo;
import lab2.finance.Accounting;
import lab2.common.DatePeriod;
import lab2.quality.License;
import lab2.clients.Client;
import lab2.common.Address;
import lab2.staff.Employee;
import lab2.quality.Batch;
import lab2.catalog.Drug;
import lab2.common.Date;

//* Готовые объекты с правильными данными: тест меняет только то, что проверяет
export namespace lab2::test {
    inline constexpr int LONG_LIFE_DAYS = 300;

    //* Дата в тестах постоянная, поэтому результат не зависит от дня запуска
    [[nodiscard]] common::Date       today            ();
    [[nodiscard]] common::DatePeriod period_ending_in (int days);

    [[nodiscard]] common::Address       address       (const std::string& city = "Минск");
    [[nodiscard]] common::ContactInfo   contacts      ();
    [[nodiscard]] catalog::Manufacturer manufacturer  ();
    [[nodiscard]] catalog::DosageForm   tablets       ();
    [[nodiscard]] catalog::DosageForm   cold_solution ();

    [[nodiscard]] std::unique_ptr<catalog::Drug> make_otc        (const std::string& sku = "OTC", const std::string& substance = "Paracetamol");
    [[nodiscard]] std::unique_ptr<catalog::Drug> make_cold       (const std::string& sku = "COLD");
    [[nodiscard]] std::unique_ptr<catalog::Drug> make_controlled (const std::string& sku = "CTRL");

    [[nodiscard]] quality::QualityCertificate certificate (const std::string& batch_number);
    [[nodiscard]] quality::License            license     (catalog::LicenseKind kind);

    //* Партия на карантине, закупочная цена 10 рублей
    [[nodiscard]] quality::Batch new_batch      (const std::string& number, const catalog::Drug& drug, int days_left = LONG_LIFE_DAYS);

    //* Срок может быть отрицательным: партия выпущена в продажу, а потом истекла
    [[nodiscard]] quality::Batch released_batch (const std::string& number, const catalog::Drug& drug, int days_left = LONG_LIFE_DAYS);

    //* Аптека с лицензией, договором (скидка 5%) и лимитом 1000 рублей
    [[nodiscard]] std::unique_ptr<clients::PharmacyClient> make_pharmacy(const std::string& id = "APT");

    //* Все сотрудники приняты 800 дней назад с окладом 1000 рублей
    [[nodiscard]] std::unique_ptr<staff::Storekeeper> make_storekeeper (const std::string& id = "K-1");
    [[nodiscard]] std::unique_ptr<staff::Driver>      make_driver      (const std::string& id = "V-1");
    [[nodiscard]] std::unique_ptr<staff::Manager>     make_manager     (const std::string& id = "M-1");

    //* Три зоны, все пригодны к приёму: обычная на 500 упаковок, холодная и сейф на 100
    [[nodiscard]] warehouse::Warehouse   make_warehouse  ();
    [[nodiscard]] finance::Accounting    make_accounting (int balance_rubles = 10'000);

    //* Компания с одной аптекой, тремя сотрудниками, фургоном и пустым складом
    [[nodiscard]] company::PharmaCompany make_company    (int balance_rubles = 10'000);
}
