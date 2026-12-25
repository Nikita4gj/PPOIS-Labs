module;

#include <utility>
#include <memory>
#include <string>

module lab2.cli.demo_data;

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
import lab2.sales.Discount;
import lab2.staff.Employee;
import lab2.quality.Batch;
import lab2.staff.Payroll;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.common.Date;

namespace lab2::cli {
    namespace {
        //* Сроки в демонстрационных данных отсчитываются от сегодняшней даты, чтобы не устарели
        constexpr int DAYS_AGO_MADE   = 100;
        constexpr int DAYS_AGO_HIRED  = 1000;
        constexpr int SHORT_LIFE_DAYS = 20;
        constexpr int LONG_LIFE_DAYS  = 400;

        common::DatePeriod period_until(common::Date today, int days_left)
        {
            return common::DatePeriod(today.plus_days(-DAYS_AGO_MADE), today.plus_days(days_left));
        }

        common::Address minsk_address(const std::string& street, const std::string& building)
        {
            return common::Address("Минск", street, building, "220030");
        }

        warehouse::Warehouse make_warehouse()
        {
            constexpr double room_celsius = 20.0;
            constexpr double cold_celsius = 5.0;

            warehouse::Warehouse warehouse("Центральный склад", minsk_address("Промышленная", "4"));

            warehouse.add_zone(std::make_unique<warehouse::RoomZone>("ROOM-1", common::Quantity(10'000), 65));
            warehouse.add_zone(std::make_unique<warehouse::ColdZone>("COLD-1", common::Quantity(2'000), 1));
            warehouse.add_zone(std::make_unique<warehouse::SafeZone>("SAFE-1", common::Quantity(500)));

            warehouse.record_temperature("ROOM-1", room_celsius);
            warehouse.record_temperature("COLD-1", cold_celsius);
            warehouse.record_temperature("SAFE-1", room_celsius);

            return warehouse;
        }

        finance::Accounting make_accounting()
        {
            finance::BankAccount account("BY20-PHARMA", common::Money::from_rubles(100'000));
            finance::BankAccount budget_account("BY00-BUDGET", common::Money());

            return finance::Accounting(std::move(account), std::move(budget_account), finance::TaxCalculator(10, 20));
        }

        catalog::Manufacturer make_manufacturer(common::Date today)
        {
            common::ContactInfo contacts("Отдел продаж", "+375172200000", "sales@zavod.by");

            return catalog::Manufacturer("Завод медпрепаратов", "Беларусь", std::move(contacts), today.plus_days(LONG_LIFE_DAYS));
        }

        void add_drugs(company::PharmaCompany& company, common::Date today)
        {
            const catalog::Manufacturer   manufacturer = make_manufacturer(today);
            const catalog::ActiveSubstance paracetamol("Paracetamol", 500);

            const catalog::DosageForm tablets(catalog::FormKind::tablets, 20, 15.0, 25.0);
            const catalog::DosageForm cold_solution(catalog::FormKind::solution, 5, 2.0, 8.0);

            company.add_drug(std::make_unique<catalog::OverTheCounterDrug>("PARA", "Парацетамол", paracetamol, tablets, manufacturer, 6));
            company.add_drug(std::make_unique<catalog::OverTheCounterDrug>("PANA", "Панадол", paracetamol, tablets, manufacturer, 6));

            company.add_drug(std::make_unique<catalog::PrescriptionDrug>(
                "AMOX", "Амоксициллин", catalog::ActiveSubstance("Amoxicillin", 500), tablets, manufacturer, 30, 2));
            company.add_drug(std::make_unique<catalog::PrescriptionDrug>(
                "INSU", "Инсулин", catalog::ActiveSubstance("Insulin", 4), cold_solution, manufacturer, 60, 5));
            company.add_drug(std::make_unique<catalog::ControlledDrug>(
                "TRAM", "Трамадол", catalog::ActiveSubstance("Tramadol", 50), tablets, manufacturer, "список А", common::Quantity(50)));
        }

        void add_pharmacy(company::PharmaCompany& company, common::Date today)
        {
            auto pharmacy = std::make_unique<clients::PharmacyClient>(
                "APT", "Аптека Здоровье", minsk_address("Ленина", "10"),
                common::ContactInfo("Анна Ковалёва", "+375291112233", "apteka@mail.by"), common::Money::from_rubles(5'000));

            pharmacy->open_outlet(minsk_address("Сурганова", "5"));
            pharmacy->add_license(quality::License("Ф-101", catalog::LicenseKind::pharmacy, period_until(today, LONG_LIFE_DAYS)));
            pharmacy->sign_contract(clients::Contract("Д-1", period_until(today, LONG_LIFE_DAYS), 5));

            company.register_client(std::move(pharmacy));
        }

        void add_hospital(company::PharmaCompany& company, common::Date today)
        {
            constexpr int beds_count = 300;

            auto hospital = std::make_unique<clients::HospitalClient>(
                "HOSP", "Городская больница №2", common::Address("Гомель", "Советская", "44", "246000"),
                common::ContactInfo("Олег Мороз", "+375232445566", "zakup@hospital.by"), common::Money::from_rubles(20'000), beds_count, true);

            hospital->add_license(quality::License("Ф-202", catalog::LicenseKind::pharmacy, period_until(today, LONG_LIFE_DAYS)));
            hospital->add_license(quality::License("С-202", catalog::LicenseKind::controlled, period_until(today, LONG_LIFE_DAYS)));
            hospital->sign_contract(clients::Contract("Д-2", period_until(today, LONG_LIFE_DAYS), 10));

            company.register_client(std::move(hospital));
        }

        void add_wholesaler(company::PharmaCompany& company, common::Date today)
        {
            auto wholesaler = std::make_unique<clients::WholesalerClient>(
                "OPT", "ФармОпт", common::Address("Брест", "Московская", "202", "224000"),
                common::ContactInfo("Игорь Лис", "+375162778899", "opt@farmopt.by"), common::Money::from_rubles(50'000),
                common::Money::from_rubles(500));

            wholesaler->add_region("Брестская область");
            wholesaler->sign_contract(clients::Contract("Д-3", period_until(today, SHORT_LIFE_DAYS), 7));

            company.register_client(std::move(wholesaler));
        }

        void add_staff(company::PharmaCompany& company, common::Date today)
        {
            const common::Date  hired  = today.plus_days(-DAYS_AGO_HIRED);
            const common::Money salary = common::Money::from_rubles(1'800);

            auto manager = std::make_unique<staff::Manager>("M-1", "Мария Зайцева", hired, salary, 3);
            manager->assign_client(company.clients().find("APT"));
            manager->assign_client(company.clients().find("HOSP"));

            auto senior_storekeeper = std::make_unique<staff::Storekeeper>("K-1", "Пётр Козлов", hired, salary);
            senior_storekeeper->grant_safe_access();

            company.hire(std::move(manager));
            company.hire(std::move(senior_storekeeper));
            company.hire(std::make_unique<staff::Storekeeper>("K-2", "Илья Новик", hired, salary));
            company.hire(std::make_unique<staff::Driver>("V-1", "Сергей Волк", hired, salary, today.plus_days(LONG_LIFE_DAYS)));
            company.hire(std::make_unique<staff::Driver>("V-2", "Денис Рак", hired, salary, today.plus_days(LONG_LIFE_DAYS)));
        }

        void add_batch(company::PharmaCompany& company, const std::string& sku, const std::string& batch_number,
                       int days_left, common::Money purchase_price, common::Date today)
        {
            constexpr int packs_in_batch = 200;

            quality::Batch                    batch(batch_number, company.catalog().find(sku), period_until(today, days_left), purchase_price);
            const quality::QualityCertificate certificate("К-" + batch_number, "Центр экспертиз", batch_number, today.plus_days(days_left));

            company.receive_batch(std::move(batch), certificate, common::Quantity(packs_in_batch), today);
        }
    }

    company::PharmaCompany make_demo_company(common::Date today)
    {
        company::PharmaCompany company("ФармСбыт", make_warehouse(), make_accounting(), staff::Payroll(13, 1), sales::PriceList("Основной"));

        add_drugs(company, today);
        add_pharmacy(company, today);
        add_hospital(company, today);
        add_wholesaler(company, today);
        add_staff(company, today);

        company.add_vehicle(std::make_unique<delivery::Van>("1234 AB-7", common::Quantity(600), true));
        company.add_vehicle(std::make_unique<delivery::RefrigeratedTruck>("5678 CD-7", common::Quantity(2'000), 5.0));

        company.add_discount(std::make_unique<sales::VolumeDiscount>("За объём", common::Quantity(100), 8));
        company.add_discount(std::make_unique<sales::ContractDiscount>("По договору", 15));

        //* У парацетамола две партии с разным сроком: видно, что первой уходит та, что истекает раньше
        add_batch(company, "PARA", "PARA-NEW", LONG_LIFE_DAYS, common::Money::from_rubles(2, 40), today);
        add_batch(company, "PARA", "PARA-OLD", SHORT_LIFE_DAYS, common::Money::from_rubles(2, 40), today);
        add_batch(company, "PANA", "PANA-1", LONG_LIFE_DAYS, common::Money::from_rubles(4, 10), today);
        add_batch(company, "AMOX", "AMOX-1", LONG_LIFE_DAYS, common::Money::from_rubles(7, 80), today);
        add_batch(company, "INSU", "INSU-1", LONG_LIFE_DAYS, common::Money::from_rubles(31), today);
        add_batch(company, "TRAM", "TRAM-1", LONG_LIFE_DAYS, common::Money::from_rubles(12, 50), today);

        return company;
    }
}
