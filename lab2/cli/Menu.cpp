module;

#include <cstddef>
#include <ostream>
#include <utility>
#include <memory>
#include <string>

module lab2.cli.Menu;

import lab2.quality.QualityCertificate;
import lab2.warehouse.InventoryCheck;
import lab2.company.PharmaCompany;
import lab2.catalog.Manufacturer;
import lab2.clients.CreditLimit;
import lab2.quality.BatchRecall;
import lab2.sales.ProductReturn;
import lab2.warehouse.StockItem;
import lab2.common.DatePeriod;
import lab2.common.Quantity;
import lab2.finance.Invoice;
import lab2.finance.Payment;
import lab2.sales.OrderItem;
import lab2.sales.PriceList;
import lab2.clients.Client;
import lab2.staff.Employee;
import lab2.errors.Errors;
import lab2.quality.Batch;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.common.Date;
import lab2.sales.Order;

namespace lab2::cli {
    namespace {
        constexpr int MAX_DISTANCE_KM    = 1'000;
        constexpr int MAX_SKIPPED_DAYS   = 365;
        constexpr int MAX_SHELF_DAYS     = 3'650;
        constexpr int MAX_ABS_CELSIUS    = 60;
        constexpr int CONTRACT_WARN_DAYS = 30;

        constexpr int NO  = 0;
        constexpr int YES = 1;
    }

    Menu::Menu(std::istream& in, std::ostream& out, company::PharmaCompany& company, common::Date today)
        : out_(out),
          company_(company),
          reader_(in, out),
          today_(today)
    {
        commands_.push_back({ .title = "Выход", .action = {} });

        add_view_commands();
        add_order_commands();
        add_stock_commands();
        add_staff_commands();
    }

    void Menu::add_view_commands()
    {
        commands_.push_back({ .title = "Каталог, цены и остатки", .action = [this] { show_catalog(); } });
        commands_.push_back({ .title = "Найти препарат",          .action = [this] { search_drugs(); } });
        commands_.push_back({ .title = "Клиенты",                 .action = [this] { show_clients(); } });
        commands_.push_back({ .title = "Склад по партиям",        .action = [this] { show_stock(); } });
        commands_.push_back({ .title = "Заказы",                  .action = [this] { show_orders(); } });
        commands_.push_back({ .title = "Сотрудники",              .action = [this] { show_staff(); } });
        commands_.push_back({ .title = "Отчёт",                   .action = [this] { show_report(); } });
    }

    void Menu::add_order_commands()
    {
        commands_.push_back({ .title = "Оформить заказ",                 .action = [this] { make_order(); } });
        commands_.push_back({ .title = "Дополнить черновик заказа",      .action = [this] { continue_order(); } });
        commands_.push_back({ .title = "Убрать препарат из черновика",   .action = [this] { remove_from_order(); } });
        commands_.push_back({ .title = "Отгрузить заказ",                .action = [this] { ship_order(); } });
        commands_.push_back({ .title = "Подтвердить доставку",           .action = [this] { deliver_order(); } });
        commands_.push_back({ .title = "Оплатить счёт",                  .action = [this] { pay_order(); } });
        commands_.push_back({ .title = "Отменить заказ",                 .action = [this] { cancel_order(); } });
        commands_.push_back({ .title = "Принять возврат",                .action = [this] { accept_return(); } });
    }

    void Menu::add_stock_commands()
    {
        commands_.push_back({ .title = "Принять партию",                 .action = [this] { receive_batch(); } });
        commands_.push_back({ .title = "Отозвать партию",                .action = [this] { recall_batch(); } });
        commands_.push_back({ .title = "Собрать отозванное у клиентов",  .action = [this] { collect_recalled(); } });
        commands_.push_back({ .title = "Списать негодный товар",         .action = [this] { write_off(); } });
        commands_.push_back({ .title = "Провести инвентаризацию партии", .action = [this] { take_inventory(); } });
        commands_.push_back({ .title = "Записать температуру зоны",      .action = [this] { record_temperature(); } });
    }

    void Menu::add_staff_commands()
    {
        commands_.push_back({ .title = "Принять кладовщика",             .action = [this] { hire_storekeeper(); } });
        commands_.push_back({ .title = "Уволить сотрудника",             .action = [this] { fire_employee(); } });
        commands_.push_back({ .title = "Повысить оклад",                 .action = [this] { raise_salary(); } });
        commands_.push_back({ .title = "Начислить зарплату",             .action = [this] { pay_salaries(); } });
        commands_.push_back({ .title = "Перечислить НДС",                .action = [this] { pay_vat(); } });
        commands_.push_back({ .title = "Обслужить машины",               .action = [this] { service_vehicles(); } });
        commands_.push_back({ .title = "Перевести дату вперёд",          .action = [this] { skip_days(); } });
    }

    void Menu::print_commands() const
    {
        out_ << "\n=== " << company_.name() << ", сегодня " << today_.to_string() << " ===\n";

        for(std::size_t number = 0; number < commands_.size(); ++number)
            out_ << number << ". " << commands_[number].title << '\n';
    }

    void Menu::run()
    {
        try
        {
            while(true)
            {
                print_commands();

                const int last_command = static_cast<int>(commands_.size()) - 1;
                const int choice       = reader_.read_int("Выбор", 0, last_command);

                if(choice == 0)
                    return;

                execute(commands_[static_cast<std::size_t>(choice)]);
            }
        }
        catch(const EndOfInputError&)
        {
            out_ << "\nВвод закончился, программа завершает работу\n";
        }
    }

    //* Нарушение правил домена это обычный ответ пользователю, а не авария: печатаем причину и возвращаемся в меню
    void Menu::execute(const Command& command)
    {
        out_ << "--- " << command.title << " ---\n";

        try
        {
            command.action();
        }
        catch(const errors::PharmaError& error)
        {
            out_ << "Отказ: " << error.what() << '\n';
        }
    }

    void Menu::show_catalog() const
    {
        for(const auto& drug : company_.catalog().drugs())
            show_drug(*drug);
    }

    void Menu::show_drug(const catalog::Drug& drug) const
    {
        const common::Quantity  available = company_.warehouse().available(drug, today_);
        const sales::PriceList& prices    = company_.sales().prices();
        const std::string       price     = prices.has_price(drug) ? prices.price_of(drug).to_string() : "не назначена";

        out_ << drug.sku() << ": " << drug.label() << ", " << drug.sale_note()
             << ", доступно " << available.packs() << " уп., цена " << price << '\n';
    }

    void Menu::search_drugs()
    {
        const std::string part = reader_.read_line("Часть названия");

        for(const catalog::Drug* drug : company_.catalog().search_by_name(part))
        {
            const catalog::Manufacturer& manufacturer = drug->manufacturer();
            const std::string            origin       = manufacturer.is_domestic() ? "отечественный" : "импортный";

            show_drug(*drug);
            out_ << "  " << origin << ", " << manufacturer.name() << ", " << manufacturer.contacts().email() << '\n';
        }
    }

    void Menu::show_clients() const
    {
        for(const auto& client : company_.clients().clients())
        {
            const clients::CreditLimit& credit = client->credit();

            out_ << client->id() << ": " << client->name() << " (" << client->category() << "), " << client->address().to_string()
                 << ", тел. " << client->contacts().masked_phone()
                 << ", долг " << credit.used().to_string() << " из " << credit.limit().to_string()
                 << ", отсрочка " << client->payment_delay_days() << " дн.\n";
        }

        out_ << "Всего должны клиенты: " << company_.clients().total_debt().to_string() << '\n';

        for(const clients::Client* client : company_.clients().with_expiring_contracts(today_, CONTRACT_WARN_DAYS))
            out_ << "Договор заканчивается или уже не действует: " << client->name() << '\n';
    }

    void Menu::show_stock() const
    {
        for(const auto& zone : company_.warehouse().zones())
        {
            out_ << zone->summary() << '\n';

            for(const warehouse::StockItem& item : zone->items())
            {
                const quality::Batch& batch    = item.batch();
                const std::string     sellable = batch.is_sellable(today_) ? "" : ", не продаётся";

                out_ << "  " << batch.number() << ": " << batch.drug().name() << ", лежит " << item.on_hand().packs()
                     << " уп., в резерве " << item.reserved().packs() << ", годен до " << batch.expires_on().to_string() << sellable << '\n';
            }
        }
    }

    void Menu::show_orders() const
    {
        for(const auto& order : company_.sales().orders())
        {
            out_ << order->number() << ": " << order->client().name() << ", " << sales::to_string(order->status())
                 << ", " << order->total().to_string() << '\n';

            for(const sales::OrderItem& item : order->items())
                out_ << "  " << item.drug().sku() << ", " << item.quantity().packs() << " уп. по " << item.unit_price().to_string()
                     << ", скидка " << item.discount_percent() << "%\n";
        }
    }

    void Menu::show_staff() const
    {
        for(const staff::Employee* employee : company_.staff().all())
        {
            out_ << employee->id() << ": " << employee->full_name() << ", " << employee->position()
                 << ", стаж " << employee->experience_years(today_) << " г., начислено " << employee->salary().to_string()
                 << ", на руки " << company_.payroll().net_salary(*employee).to_string() << '\n';
        }
    }

    void Menu::show_report() const
    {
        out_ << company_.report(today_).to_text();
    }

    void Menu::make_order()
    {
        show_clients();

        const std::string   client_id = reader_.read_line("Код клиента");
        const sales::Order& order     = company_.create_order(client_id, today_);

        show_catalog();
        out_ << "Создан черновик " << order.number() << ". При отказе его можно дополнить или отменить\n";
        fill_and_confirm(order.number());
    }

    void Menu::continue_order()
    {
        show_orders();
        fill_and_confirm(reader_.read_line("Номер заказа"));
    }

    void Menu::remove_from_order()
    {
        show_orders();

        const std::string order_number = reader_.read_line("Номер заказа");
        const std::string sku          = reader_.read_line("Артикул препарата");

        company_.remove_from_order(order_number, sku);

        out_ << "Препарат " << sku << " убран из заказа " << order_number << '\n';
    }

    void Menu::fill_and_confirm(const std::string& order_number)
    {
        int wants_more = YES;

        while(wants_more == YES)
        {
            const std::string      sku      = reader_.read_line("Артикул препарата");
            const common::Quantity quantity = reader_.read_quantity("Сколько упаковок");

            company_.add_to_order(order_number, sku, quantity, today_);
            suggest_analog(sku);

            wants_more = reader_.read_int("Добавить ещё препарат? 1 - да, 0 - нет", NO, YES);
        }

        company_.confirm_order(order_number, today_);

        const common::Money total = company_.sales().find_order(order_number).total();
        out_ << "Заказ " << order_number << " подтверждён на " << total.to_string() << ", товар отложен\n";
    }

    void Menu::suggest_analog(const std::string& sku)
    {
        const catalog::Drug& drug = company_.catalog().find(sku);

        if(!company_.warehouse().available(drug, today_).is_zero())
            return;

        const catalog::Drug* analog = company_.cheapest_analog(sku, today_);

        if(analog != nullptr)
            out_ << "Препарата нет на складе, есть аналог: " << analog->sku() << ", " << analog->label() << '\n';
    }

    void Menu::ship_order()
    {
        show_orders();
        show_staff();

        const std::string order_number   = reader_.read_line("Номер заказа");
        const std::string storekeeper_id = reader_.read_line("Табельный номер кладовщика");
        const std::string driver_id      = reader_.read_line("Табельный номер водителя");
        const int         distance_km    = reader_.read_int("Расстояние, км", 1, MAX_DISTANCE_KM);

        company_.ship_order(order_number, storekeeper_id, driver_id, distance_km, today_);

        const finance::Invoice& invoice = company_.accounting().find_invoice(order_number);

        out_ << "Отгружено: " << company_.delivery().find_shipment(order_number).route().to_string() << '\n';
        out_ << "Выставлен счёт " << invoice.number() << " на " << invoice.amount().to_string()
             << ", оплатить до " << invoice.due().to_string() << '\n';
    }

    void Menu::deliver_order()
    {
        const std::string order_number = reader_.read_line("Номер заказа");

        company_.deliver_order(order_number, today_);

        out_ << "Заказ " << order_number << " доставлен\n";
    }

    void Menu::pay_order()
    {
        const std::string       order_number = reader_.read_line("Номер заказа");
        const finance::Invoice& invoice      = company_.accounting().find_invoice(order_number);

        out_ << "Осталось заплатить " << invoice.debt().to_string() << ", пеня " << invoice.penalty(today_).to_string() << '\n';

        const common::Money          amount      = reader_.read_money("Сумма");
        const int                    method_code = reader_.read_int("Способ: 0 - перевод, 1 - карта, 2 - наличные", 0, 2);
        const finance::PaymentMethod method      = static_cast<finance::PaymentMethod>(method_code);

        company_.pay_order(order_number, amount, method, today_);

        out_ << "Оплата принята, осталось " << invoice.debt().to_string() << '\n';
    }

    void Menu::cancel_order()
    {
        const std::string order_number = reader_.read_line("Номер заказа");

        company_.cancel_order(order_number);

        out_ << "Заказ " << order_number << " отменён, резерв снят\n";
    }

    void Menu::accept_return()
    {
        const std::string         order_number = reader_.read_line("Номер заказа");
        const std::string         sku          = reader_.read_line("Артикул препарата");
        const common::Quantity    quantity     = reader_.read_quantity("Сколько упаковок");
        const int                 reason_code  = reader_.read_int("Причина: 0 - брак, 1 - не тот товар, 2 - лишнее", 0, 2);
        const sales::ReturnReason reason       = static_cast<sales::ReturnReason>(reason_code);

        const common::Money amount = company_.accept_return(order_number, sku, quantity, reason, today_);

        out_ << "Возврат принят, клиенту выплачено " << amount.to_string() << '\n';
    }

    void Menu::receive_batch()
    {
        show_catalog();

        const catalog::Drug&   drug         = company_.catalog().find(reader_.read_line("Артикул препарата"));
        const std::string      batch_number = reader_.read_line("Номер партии");
        const int              shelf_days   = reader_.read_int("Срок годности, дней от сегодня", 1, MAX_SHELF_DAYS);
        const common::Money    price        = reader_.read_money("Закупочная цена упаковки");
        const common::Quantity quantity     = reader_.read_quantity("Сколько упаковок");
        const std::string      certificate_number = reader_.read_line("Номер сертификата качества");

        const common::Date                expires_on = today_.plus_days(shelf_days);
        const quality::QualityCertificate certificate(certificate_number, "Центр экспертиз", batch_number, expires_on);
        quality::Batch                    batch(batch_number, drug, common::DatePeriod(today_, expires_on), price);

        company_.receive_batch(std::move(batch), certificate, quantity, today_);

        out_ << "Партия " << batch_number << " принята на склад\n";
    }

    void Menu::recall_batch()
    {
        show_stock();

        const std::string             batch_number  = reader_.read_line("Номер партии");
        const std::string             reason        = reader_.read_line("Причина отзыва");
        const int                     severity_code = reader_.read_int("Опасность: 0 - низкая, 1 - серьёзная, 2 - критическая", 0, 2);
        const quality::RecallSeverity severity      = static_cast<quality::RecallSeverity>(severity_code);

        const quality::BatchRecall recall = company_.recall_batch(batch_number, reason, severity, today_);

        out_ << "Партия снята с продажи. Вернуть от клиентов: " << recall.remaining().packs()
             << " уп. до " << recall.deadline().to_string() << '\n';

        if(recall.requires_public_warning())
            out_ << "Нужно публичное предупреждение\n";
    }

    void Menu::show_recalls() const
    {
        for(const quality::BatchRecall& recall : company_.recalls())
        {
            const std::string overdue = recall.is_overdue(today_) ? ", срок вышел" : "";

            out_ << recall.batch_number() << ": " << recall.reason() << ", осталось вернуть " << recall.remaining().packs()
                 << " уп. до " << recall.deadline().to_string() << overdue << '\n';
        }
    }

    void Menu::collect_recalled()
    {
        show_recalls();

        const std::string      batch_number = reader_.read_line("Номер партии");
        const common::Quantity quantity     = reader_.read_quantity("Сколько упаковок вернули");

        company_.register_recovered(batch_number, quantity);

        out_ << "Учтено\n";
    }

    void Menu::write_off()
    {
        const common::Money loss = company_.write_off(today_);

        out_ << "Списано товара на " << loss.to_string() << '\n';
    }

    void Menu::take_inventory()
    {
        show_stock();

        const std::string batch_number = reader_.read_line("Номер партии");
        const int         counted      = reader_.read_int("Сколько упаковок насчитали", 0, common::Quantity::MAX_PACKS);

        warehouse::InventoryCheck check(today_);
        check.record_count(batch_number, common::Quantity(counted));

        const bool has_discrepancy = !check.discrepancies(company_.warehouse()).empty();
        company_.take_inventory(check);

        out_ << (has_discrepancy ? "Остаток исправлен\n" : "Расхождений нет\n");
    }

    void Menu::record_temperature()
    {
        const std::string zone_code = reader_.read_line("Код зоны");
        const int         celsius   = reader_.read_int("Температура, °C", -MAX_ABS_CELSIUS, MAX_ABS_CELSIUS);

        company_.record_temperature(zone_code, static_cast<double>(celsius));

        out_ << "Замер записан\n";
    }

    void Menu::hire_storekeeper()
    {
        const std::string   id              = reader_.read_line("Табельный номер");
        const std::string   full_name       = reader_.read_line("Имя и фамилия");
        const common::Money base_salary     = reader_.read_money("Оклад");
        const int           has_safe_access = reader_.read_int("Допуск к сейфу? 1 - да, 0 - нет", NO, YES);

        auto storekeeper = std::make_unique<staff::Storekeeper>(id, full_name, today_, base_salary);

        if(has_safe_access == YES)
            storekeeper->grant_safe_access();

        company_.hire(std::move(storekeeper));

        out_ << full_name << " принят(а) на работу\n";
    }

    void Menu::fire_employee()
    {
        show_staff();

        const std::string id = reader_.read_line("Табельный номер");

        company_.fire(id);

        out_ << "Сотрудник " << id << " уволен\n";
    }

    void Menu::raise_salary()
    {
        show_staff();

        const std::string id      = reader_.read_line("Табельный номер");
        const int         percent = reader_.read_int("На сколько процентов", 1, common::FULL_PERCENT);

        company_.raise_salary(id, percent);

        out_ << "Оклад повышен\n";
    }

    void Menu::pay_salaries()
    {
        const common::Money total = company_.pay_salaries();

        out_ << "Начислено " << total.to_string() << ", на счёте осталось " << company_.accounting().account().balance().to_string() << '\n';
    }

    void Menu::pay_vat()
    {
        const common::Money paid = company_.pay_vat();

        out_ << "В бюджет перечислено " << paid.to_string() << '\n';
    }

    void Menu::service_vehicles()
    {
        out_ << "Обслужено машин: " << company_.service_vehicles() << '\n';
    }

    void Menu::skip_days()
    {
        const int days = reader_.read_int("На сколько дней", 1, MAX_SKIPPED_DAYS);

        today_ = today_.plus_days(days);

        out_ << "Сегодня " << today_.to_string() << '\n';
    }
}
