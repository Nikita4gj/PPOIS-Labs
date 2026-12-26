module;

#include <utility>
#include <format>
#include <memory>
#include <string>
#include <vector>

module lab2.company.PharmaCompany;

import lab2.quality.QualityCertificate;
import lab2.warehouse.InventoryCheck;
import lab2.company.CompanyReport;
import lab2.warehouse.Reservation;
import lab2.quality.BatchRecall;
import lab2.sales.ProductReturn;
import lab2.warehouse.Warehouse;
import lab2.finance.Accounting;
import lab2.delivery.Shipment;
import lab2.delivery.Vehicle;
import lab2.common.Quantity;
import lab2.finance.Payment;
import lab2.sales.PriceList;
import lab2.clients.Client;
import lab2.delivery.Route;
import lab2.sales.Discount;
import lab2.staff.Employee;
import lab2.errors.Errors;
import lab2.quality.Batch;
import lab2.staff.Payroll;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.common.Date;
import lab2.sales.Order;

namespace lab2::company {
    PharmaCompany::PharmaCompany(std::string name, warehouse::Warehouse warehouse, finance::Accounting accounting,
                                 staff::Payroll payroll, sales::PriceList prices)
        : name_(std::move(name)),
          warehouse_(std::move(warehouse)),
          sales_(std::move(prices)),
          accounting_(std::move(accounting)),
          payroll_(payroll),
          return_numbers_("ВЗ")
    {
        errors::require(!name_.empty(), "У компании должно быть название");
    }

    void PharmaCompany::add_drug(std::unique_ptr<catalog::Drug> drug)
    {
        catalog_.add(std::move(drug));
    }

    void PharmaCompany::register_client(std::unique_ptr<clients::Client> client)
    {
        clients_.add(std::move(client));
    }

    void PharmaCompany::hire(std::unique_ptr<staff::Manager> manager)
    {
        staff_.hire(std::move(manager));
    }

    void PharmaCompany::hire(std::unique_ptr<staff::Storekeeper> storekeeper)
    {
        staff_.hire(std::move(storekeeper));
    }

    void PharmaCompany::hire(std::unique_ptr<staff::Driver> driver)
    {
        staff_.hire(std::move(driver));
    }

    void PharmaCompany::fire(const std::string& employee_id)
    {
        staff_.fire(employee_id);
    }

    void PharmaCompany::raise_salary(const std::string& employee_id, int percent)
    {
        staff_.find(employee_id).raise_salary(percent);
    }

    void PharmaCompany::add_vehicle(std::unique_ptr<delivery::Vehicle> vehicle)
    {
        delivery_.add_vehicle(std::move(vehicle));
    }

    void PharmaCompany::add_discount(std::unique_ptr<sales::Discount> discount)
    {
        sales_.add_discount(std::move(discount));
    }

    void PharmaCompany::record_temperature(const std::string& zone_code, double celsius)
    {
        warehouse_.record_temperature(zone_code, celsius);
    }

    void PharmaCompany::receive_batch(quality::Batch batch, const quality::QualityCertificate& certificate,
                                      common::Quantity quantity, common::Date today)
    {
        const catalog::Drug& drug           = batch.drug();
        const common::Money  purchase_price = batch.purchase_price();
        const common::Money  cost           = purchase_price.times(quantity.packs());

        accounting_.ensure_can_pay(cost);
        batch.release(certificate, today);
        warehouse_.accept(std::move(batch), quantity, today);

        accounting_.pay_expense(cost);
        sales_.set_price(drug, purchase_price, drug.max_markup_percent());
    }

    const sales::Order& PharmaCompany::create_order(const std::string& client_id, common::Date today)
    {
        return sales_.create_order(clients_.find(client_id), today);
    }

    void PharmaCompany::add_to_order(const std::string& order_number, const std::string& sku, common::Quantity quantity, common::Date today)
    {
        sales::Order&        order = sales_.find_order(order_number);
        const catalog::Drug& drug  = catalog_.find(sku);

        sales_.add_item(order, drug, quantity, today);
    }

    void PharmaCompany::remove_from_order(const std::string& order_number, const std::string& sku)
    {
        sales_.find_order(order_number).remove_item(sku);
    }

    void PharmaCompany::confirm_order(const std::string& order_number, common::Date today)
    {
        sales_.confirm(sales_.find_order(order_number), warehouse_, today);
    }

    void PharmaCompany::cancel_order(const std::string& order_number)
    {
        sales_.cancel(sales_.find_order(order_number), warehouse_);
    }

    void PharmaCompany::ship_order(const std::string& order_number, const std::string& storekeeper_id,
                                   const std::string& driver_id, int distance_km, common::Date today)
    {
        sales::Order&          order       = sales_.find_order(order_number);
        const clients::Client& client      = order.client();
        staff::Storekeeper&    storekeeper = staff_.find_storekeeper(storekeeper_id);
        staff::Driver&         driver      = staff_.find_driver(driver_id);
        const delivery::Route  route(warehouse_.address(), client.address(), distance_km);

        //* Всё, что может отказать, проверяется до того, как товар списан со склада
        order.ensure_status(sales::OrderStatus::confirmed);
        driver.ensure_can_drive(today, route.travel_hours());

        delivery::Vehicle&  vehicle   = delivery_.pick_vehicle(order.drugs(), order.total_packs());
        const common::Money trip_cost = vehicle.trip_cost(route);
        accounting_.ensure_can_pay(trip_cost);

        std::vector<warehouse::Reservation> lots = warehouse_.ship(order_number, storekeeper, today);
        delivery_.dispatch(order_number, route, std::move(lots), vehicle, driver, today);

        accounting_.pay_expense(trip_cost);
        accounting_.issue_invoice(order_number, order.total(), today.plus_days(client.payment_delay_days()));
        storekeeper.register_picking();
        order.mark_shipped();
    }

    void PharmaCompany::deliver_order(const std::string& order_number, common::Date today)
    {
        sales::Order& order = sales_.find_order(order_number);
        order.ensure_status(sales::OrderStatus::shipped);

        const delivery::Shipment& shipment = delivery_.find_shipment(order_number);
        staff::Driver&            driver   = staff_.find_driver(shipment.driver_id());

        delivery_.complete(order_number, driver);
        order.mark_delivered(today);
        close_if_settled(order);
    }

    void PharmaCompany::pay_order(const std::string& order_number, common::Money amount, finance::PaymentMethod method, common::Date today)
    {
        sales::Order& order = sales_.find_order(order_number);

        accounting_.register_payment(order_number, amount, method, today);
        order.client().repay_credit(amount);
        close_if_settled(order);
    }

    //* Заказ закрывается, когда он и доставлен, и оплачен. Порядок этих событий любой
    void PharmaCompany::close_if_settled(sales::Order& order)
    {
        const bool is_delivered = order.status() == sales::OrderStatus::delivered;
        const bool is_paid      = accounting_.find_invoice(order.number()).is_paid();

        if(!is_delivered || !is_paid)
            return;

        order.close();

        staff::Manager* manager = staff_.find_manager_of(order.client());

        if(manager != nullptr)
            manager->register_sale(order.total());
    }

    common::Money PharmaCompany::accept_return(const std::string& order_number, const std::string& sku, common::Quantity quantity,
                                               sales::ReturnReason reason, common::Date today)
    {
        sales::Order&              order = sales_.find_order(order_number);
        const sales::ProductReturn request(return_numbers_.next(), order_number, sku, quantity, reason, today);

        request.ensure_allowed(order);

        const common::Money amount = request.refund_amount(order);
        accounting_.refund(request.number(), amount, today);
        request.apply_to(order);

        return amount;
    }

    quality::BatchRecall PharmaCompany::recall_batch(const std::string& batch_number, const std::string& reason,
                                                     quality::RecallSeverity severity, common::Date today)
    {
        const common::Quantity     sold = delivery_.packs_shipped_from(batch_number);
        const quality::BatchRecall recall(batch_number, reason, severity, today, sold);

        //* Заказы, под которые отложена эта партия, отменяются: резерв и кредит клиента освобождаются
        for(const std::string& order_number : warehouse_.recall(batch_number))
            cancel_order(order_number);

        recalls_.push_back(recall);

        return recall;
    }

    void PharmaCompany::register_recovered(const std::string& batch_number, common::Quantity quantity)
    {
        for(quality::BatchRecall& recall : recalls_)
        {
            if(recall.batch_number() == batch_number)
            {
                recall.register_recovered(quantity);
                return;
            }
        }

        throw errors::NotFoundError(std::format("Партию {} не отзывали", batch_number));
    }

    common::Money PharmaCompany::write_off(common::Date today)
    {
        return warehouse_.write_off_unsellable(today);
    }

    void PharmaCompany::take_inventory(warehouse::InventoryCheck& check)
    {
        check.apply_to(warehouse_);
    }

    common::Money PharmaCompany::pay_salaries()
    {
        const std::vector<staff::Employee*> employees = staff_.all();
        const common::Money                 total     = payroll_.month_total(employees);

        //* Сначала деньги, потом обнуление премий: если денег не хватило, показатели сотрудников сохранятся
        accounting_.pay_expense(total);
        payroll_.close_month(employees);

        return total;
    }

    common::Money PharmaCompany::pay_vat()
    {
        return accounting_.pay_vat();
    }

    int PharmaCompany::service_vehicles()
    {
        return delivery_.service_vehicles();
    }

    const catalog::Drug* PharmaCompany::cheapest_analog(const std::string& sku, common::Date today) const
    {
        const catalog::Drug&              drug = catalog_.find(sku);
        std::vector<const catalog::Drug*> in_stock;

        for(const catalog::Drug* analog : catalog_.find_analogs(drug))
        {
            if(!warehouse_.available(*analog, today).is_zero())
                in_stock.push_back(analog);
        }

        return sales_.prices().cheapest(in_stock);
    }

    CompanyReport PharmaCompany::report(common::Date today) const
    {
        return CompanyReport(today, sales_, accounting_, warehouse_);
    }
}
