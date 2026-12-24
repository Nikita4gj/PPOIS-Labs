module;

#include <utility>
#include <memory>
#include <string>

module lab2.test_data;

import lab2.quality.QualityCertificate;
import lab2.catalog.ActiveSubstance;
import lab2.company.PharmaCompany;
import lab2.finance.TaxCalculator;
import lab2.warehouse.StorageZone;
import lab2.catalog.Manufacturer;
import lab2.finance.BankAccount;
import lab2.warehouse.Warehouse;
import lab2.catalog.DosageForm;
import lab2.common.ContactInfo;
import lab2.finance.Accounting;
import lab2.common.DatePeriod;
import lab2.clients.Contract;
import lab2.delivery.Vehicle;
import lab2.common.Quantity;
import lab2.quality.License;
import lab2.sales.PriceList;
import lab2.clients.Client;
import lab2.common.Address;
import lab2.staff.Employee;
import lab2.quality.Batch;
import lab2.staff.Payroll;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.common.Date;

namespace lab2::test {
    namespace {
        constexpr int DAYS_SINCE_HIRED = 800;
    }

    common::Date today()
    {
        return common::Date(2026, 6, 15);
    }

    common::DatePeriod period_ending_in(int days)
    {
        return common::DatePeriod(today().plus_days(-LONG_LIFE_DAYS), today().plus_days(days));
    }

    common::Address address(const std::string& city)
    {
        return common::Address(city, "Ленина", "1", "220000");
    }

    common::ContactInfo contacts()
    {
        return common::ContactInfo("Анна Ковалёва", "+375291112233", "anna@mail.by");
    }

    catalog::Manufacturer manufacturer()
    {
        return catalog::Manufacturer("Завод", "Беларусь", contacts(), today().plus_days(LONG_LIFE_DAYS));
    }

    catalog::DosageForm tablets()
    {
        return catalog::DosageForm(catalog::FormKind::tablets, 20, 15.0, 25.0);
    }

    catalog::DosageForm cold_solution()
    {
        return catalog::DosageForm(catalog::FormKind::solution, 5, 2.0, 8.0);
    }

    std::unique_ptr<catalog::Drug> make_otc(const std::string& sku, const std::string& substance)
    {
        return std::make_unique<catalog::OverTheCounterDrug>(
            sku, "Безрецептурный " + sku, catalog::ActiveSubstance(substance, 500), tablets(), manufacturer(), 6);
    }

    std::unique_ptr<catalog::Drug> make_cold(const std::string& sku)
    {
        return std::make_unique<catalog::PrescriptionDrug>(
            sku, "Инсулин", catalog::ActiveSubstance("Insulin", 4), cold_solution(), manufacturer(), 30, 2);
    }

    std::unique_ptr<catalog::Drug> make_controlled(const std::string& sku)
    {
        return std::make_unique<catalog::ControlledDrug>(
            sku, "Трамадол", catalog::ActiveSubstance("Tramadol", 50), tablets(), manufacturer(), "список А", common::Quantity(50));
    }

    quality::QualityCertificate certificate(const std::string& batch_number)
    {
        return quality::QualityCertificate("К-" + batch_number, "Лаборатория", batch_number, today().plus_days(LONG_LIFE_DAYS));
    }

    quality::Batch new_batch(const std::string& number, const catalog::Drug& drug, int days_left)
    {
        return quality::Batch(number, drug, period_ending_in(days_left), common::Money::from_rubles(10));
    }

    quality::Batch released_batch(const std::string& number, const catalog::Drug& drug, int days_left)
    {
        quality::Batch batch = new_batch(number, drug, days_left);
        batch.release(certificate(number), today());

        return batch;
    }

    quality::License license(catalog::LicenseKind kind)
    {
        return quality::License("Л-1", kind, period_ending_in(LONG_LIFE_DAYS));
    }

    std::unique_ptr<clients::PharmacyClient> make_pharmacy(const std::string& id)
    {
        auto pharmacy = std::make_unique<clients::PharmacyClient>(id, "Аптека", address(), contacts(), common::Money::from_rubles(1000));

        pharmacy->add_license(license(catalog::LicenseKind::pharmacy));
        pharmacy->sign_contract(clients::Contract("Д-1", period_ending_in(LONG_LIFE_DAYS), 5));

        return pharmacy;
    }

    std::unique_ptr<staff::Storekeeper> make_storekeeper(const std::string& id)
    {
        return std::make_unique<staff::Storekeeper>(id, "Пётр Козлов", today().plus_days(-DAYS_SINCE_HIRED), common::Money::from_rubles(1000));
    }

    std::unique_ptr<staff::Driver> make_driver(const std::string& id)
    {
        return std::make_unique<staff::Driver>(id, "Сергей Волк", today().plus_days(-DAYS_SINCE_HIRED), common::Money::from_rubles(1000),
                                               today().plus_days(LONG_LIFE_DAYS));
    }

    std::unique_ptr<staff::Manager> make_manager(const std::string& id)
    {
        return std::make_unique<staff::Manager>(id, "Мария Зайцева", today().plus_days(-DAYS_SINCE_HIRED), common::Money::from_rubles(1000), 10);
    }

    warehouse::Warehouse make_warehouse()
    {
        warehouse::Warehouse warehouse("Склад", address());

        warehouse.add_zone(std::make_unique<warehouse::RoomZone>("ROOM", common::Quantity(500), 60));
        warehouse.add_zone(std::make_unique<warehouse::ColdZone>("COLD", common::Quantity(100), 1));
        warehouse.add_zone(std::make_unique<warehouse::SafeZone>("SAFE", common::Quantity(100)));

        warehouse.record_temperature("ROOM", 20.0);
        warehouse.record_temperature("COLD", 5.0);
        warehouse.record_temperature("SAFE", 20.0);

        return warehouse;
    }

    finance::Accounting make_accounting(int balance_rubles)
    {
        return finance::Accounting(finance::BankAccount("BY-1", common::Money::from_rubles(balance_rubles)),
                                   finance::BankAccount("BY-TAX", common::Money()),
                                   finance::TaxCalculator(20, 10));
    }

    company::PharmaCompany make_company(int balance_rubles)
    {
        company::PharmaCompany company("Тест", make_warehouse(), make_accounting(balance_rubles),
                                       staff::Payroll(13, 1), sales::PriceList("Основной"));

        company.add_drug(make_otc());
        company.add_drug(make_controlled());
        company.register_client(make_pharmacy());

        auto manager = make_manager();
        manager->assign_client(company.clients().find("APT"));

        company.hire(std::move(manager));
        company.hire(make_storekeeper());
        company.hire(make_driver());
        company.add_vehicle(std::make_unique<delivery::Van>("VAN", common::Quantity(300), false));

        return company;
    }
}
