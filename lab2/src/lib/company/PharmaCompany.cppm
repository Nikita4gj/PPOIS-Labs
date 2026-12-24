module;

#include <memory>
#include <string>
#include <vector>

export module lab2.company.PharmaCompany;

import lab2.quality.QualityCertificate;
import lab2.common.DocumentNumerator;
import lab2.delivery.DeliveryService;
import lab2.warehouse.InventoryCheck;
import lab2.clients.ClientRegistry;
import lab2.company.CompanyReport;
import lab2.catalog.DrugCatalog;
import lab2.quality.BatchRecall;
import lab2.sales.ProductReturn;
import lab2.staff.StaffRegistry;
import lab2.warehouse.Warehouse;
import lab2.finance.Accounting;
import lab2.delivery.Vehicle;
import lab2.common.Quantity;
import lab2.finance.Payment;
import lab2.sales.OrderDesk;
import lab2.sales.PriceList;
import lab2.clients.Client;
import lab2.sales.Discount;
import lab2.staff.Employee;
import lab2.quality.Batch;
import lab2.staff.Payroll;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.common.Date;
import lab2.sales.Order;

export namespace lab2::company {
    //* Фасад: сценарии компании целиком. Каждый шаг выполняет отдел, фасад задаёт только порядок
    class PharmaCompany
    {
        private:
            //* Методы

            void close_if_settled(sales::Order& order);

        public:
            //* Создание и копирование

            PharmaCompany(std::string name, warehouse::Warehouse warehouse, finance::Accounting accounting,
                          staff::Payroll payroll, sales::PriceList prices);

            //* Доступ

            [[nodiscard]] const std::string&                       name       () const noexcept { return name_; }
            [[nodiscard]] const catalog::DrugCatalog&              catalog    () const noexcept { return catalog_; }
            [[nodiscard]] const clients::ClientRegistry&           clients    () const noexcept { return clients_; }
            [[nodiscard]] const staff::StaffRegistry&              staff      () const noexcept { return staff_; }
            [[nodiscard]] const warehouse::Warehouse&              warehouse  () const noexcept { return warehouse_; }
            [[nodiscard]] const sales::OrderDesk&                  sales      () const noexcept { return sales_; }
            [[nodiscard]] const finance::Accounting&               accounting () const noexcept { return accounting_; }
            [[nodiscard]] const staff::Payroll&                    payroll    () const noexcept { return payroll_; }
            [[nodiscard]] const delivery::DeliveryService&         delivery   () const noexcept { return delivery_; }
            [[nodiscard]] const std::vector<quality::BatchRecall>& recalls    () const noexcept { return recalls_; }

            //* Методы

            void                    add_drug           (std::unique_ptr<catalog::Drug> drug);
            void                    register_client    (std::unique_ptr<clients::Client> client);
            void                    hire               (std::unique_ptr<staff::Manager> manager);
            void                    hire               (std::unique_ptr<staff::Storekeeper> storekeeper);
            void                    hire               (std::unique_ptr<staff::Driver> driver);
            void                    fire               (const std::string& employee_id);
            void                    raise_salary       (const std::string& employee_id, int percent);
            void                    add_vehicle        (std::unique_ptr<delivery::Vehicle> vehicle);
            void                    add_discount       (std::unique_ptr<sales::Discount> discount);
            void                    record_temperature (const std::string& zone_code, double celsius);

            //* Цена препарата обновляется по новой закупке с предельной надбавкой
            void                    receive_batch      (quality::Batch batch, const quality::QualityCertificate& certificate,
                                                        common::Quantity quantity, common::Date today);
            const sales::Order&     create_order       (const std::string& client_id, common::Date today);
            void                    add_to_order       (const std::string& order_number, const std::string& sku,
                                                        common::Quantity quantity, common::Date today);
            void                    remove_from_order  (const std::string& order_number, const std::string& sku);
            void                    confirm_order      (const std::string& order_number, common::Date today);
            void                    cancel_order       (const std::string& order_number);
            void                    ship_order         (const std::string& order_number, const std::string& storekeeper_id,
                                                        const std::string& driver_id, int distance_km, common::Date today);
            void                    deliver_order      (const std::string& order_number, common::Date today);
            void                    pay_order          (const std::string& order_number, common::Money amount,
                                                        finance::PaymentMethod method, common::Date today);

            //* Возвращает сумму, которую вернули клиенту
            common::Money           accept_return      (const std::string& order_number, const std::string& sku, common::Quantity quantity,
                                                        sales::ReturnReason reason, common::Date today);
            quality::BatchRecall    recall_batch       (const std::string& batch_number, const std::string& reason,
                                                        quality::RecallSeverity severity, common::Date today);
            void                    register_recovered (const std::string& batch_number, common::Quantity quantity);
            common::Money           write_off          (common::Date today);
            void                    take_inventory     (warehouse::InventoryCheck& check);
            common::Money           pay_salaries       ();
            common::Money           pay_vat            ();
            int                     service_vehicles   ();

            //* Самый дешёвый аналог из тех, что есть на складе, nullptr, если таких нет
            [[nodiscard]] const catalog::Drug* cheapest_analog (const std::string& sku, common::Date today) const;
            [[nodiscard]] CompanyReport        report          (common::Date today) const;

        private:
            //* Поля

            //* Порядок полей важен: каталог и клиенты объявлены первыми, значит уничтожаются последними.
            //* Партии и заказы держат на них указатели
            std::string                       name_;
            catalog::DrugCatalog              catalog_;
            clients::ClientRegistry           clients_;
            staff::StaffRegistry              staff_;
            warehouse::Warehouse              warehouse_;
            sales::OrderDesk                  sales_;
            finance::Accounting               accounting_;
            staff::Payroll                    payroll_;
            delivery::DeliveryService         delivery_;
            std::vector<quality::BatchRecall> recalls_;
            common::DocumentNumerator         return_numbers_;
    };
}
