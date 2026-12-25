module;

#include <functional>
#include <iosfwd>
#include <string>
#include <vector>

export module lab2.cli.Menu;

import lab2.company.PharmaCompany;
import lab2.cli.ConsoleReader;
import lab2.catalog.Drug;
import lab2.common.Date;

export namespace lab2::cli {
    //* Меню только спрашивает, вызывает компанию и печатает результат. Правил домена здесь нет
    class Menu
    {
        private:
            //* Типы

            struct Command
            {
                std::string           title;
                std::function<void()> action;
            };

            //* Методы

            void add_view_commands     ();
            void add_order_commands    ();
            void add_stock_commands    ();
            void add_staff_commands    ();
            void print_commands        () const;
            void execute               (const Command& command);

            void show_catalog          () const;
            void show_drug             (const catalog::Drug& drug) const;
            void search_drugs          ();
            void show_clients          () const;
            void show_stock            () const;
            void show_orders           () const;
            void show_staff            () const;
            void show_report           () const;
            void show_recalls          () const;

            void make_order            ();
            void continue_order        ();
            void remove_from_order     ();
            void fill_and_confirm      (const std::string& order_number);
            void suggest_analog        (const std::string& sku);
            void ship_order            ();
            void deliver_order         ();
            void pay_order             ();
            void cancel_order          ();
            void accept_return         ();

            void receive_batch         ();
            void recall_batch          ();
            void collect_recalled      ();
            void write_off             ();
            void take_inventory        ();
            void record_temperature    ();

            void hire_storekeeper      ();
            void fire_employee         ();
            void raise_salary          ();
            void pay_salaries          ();
            void pay_vat               ();
            void service_vehicles      ();
            void skip_days             ();

        public:
            //* Создание и копирование

            Menu(std::istream& in, std::ostream& out, company::PharmaCompany& company, common::Date today);

            //* Команды внутри хранят this, у копии он указывал бы на старое меню
            Menu            (const Menu&) = delete;
            Menu& operator= (const Menu&) = delete;

            //* Методы

            void run();

        private:
            //* Поля

            std::ostream&           out_;

            //* Компанию создаёт вызывающий, она живёт дольше меню
            company::PharmaCompany& company_;
            ConsoleReader           reader_;
            common::Date            today_;
            std::vector<Command>    commands_;
    };
}
