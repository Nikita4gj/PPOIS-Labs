module;

#include <optional>
#include <string>
#include <vector>

export module lab2.clients.Client;

import lab2.clients.CreditLimit;
import lab2.common.ContactInfo;
import lab2.clients.Contract;
import lab2.common.Quantity;
import lab2.quality.License;
import lab2.common.Address;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.common.Date;

export namespace lab2::clients {
    //* Виды клиентов отличаются отсрочкой оплаты и минимальной суммой заказа
    class Client
    {
        public:
            //* Создание и копирование

            Client(std::string id, std::string name, common::Address address, common::ContactInfo contacts, common::Money credit_limit);

            Client            (const Client&) = delete;
            Client& operator= (const Client&) = delete;

            virtual ~Client() = default;

            //* Доступ

            [[nodiscard]] const std::string&         id       () const noexcept { return id_; }
            [[nodiscard]] const std::string&         name     () const noexcept { return name_; }
            [[nodiscard]] const common::Address&     address  () const noexcept { return address_; }
            [[nodiscard]] const common::ContactInfo& contacts () const noexcept { return contacts_; }
            [[nodiscard]] const CreditLimit&         credit   () const noexcept { return credit_; }

            //* Методы

            [[nodiscard]] virtual std::string   category           () const = 0;
            [[nodiscard]] virtual int           payment_delay_days () const noexcept = 0;
            [[nodiscard]] virtual common::Money min_order_total    () const noexcept;

            void                                add_license        (quality::License license);
            [[nodiscard]] bool                  has_license        (catalog::LicenseKind kind, common::Date today) const noexcept;
            void                                ensure_may_buy     (const catalog::Drug& drug, common::Date today) const;

            void                                sign_contract      (Contract contract);
            [[nodiscard]] const Contract&       active_contract    (common::Date today) const;
            [[nodiscard]] bool                  needs_new_contract (common::Date today, int days) const noexcept;

            void                                take_credit        (common::Money amount);
            void                                repay_credit       (common::Money amount);

        private:
            //* Поля

            std::string                   id_;
            std::string                   name_;
            common::Address               address_;
            common::ContactInfo           contacts_;
            CreditLimit                   credit_;
            std::vector<quality::License> licenses_;
            std::optional<Contract>       contract_;
    };

    class PharmacyClient final : public Client
    {
        public:
            //* Создание и копирование

            using Client::Client;

            //* Методы

            [[nodiscard]] std::string category           () const override;
            [[nodiscard]] int         payment_delay_days () const noexcept override;

            void                      open_outlet        (common::Address outlet);
            [[nodiscard]] bool        has_outlet_in      (const std::string& city) const noexcept;
            [[nodiscard]] bool        is_large_chain     () const noexcept;

        private:
            //* Поля

            std::vector<common::Address> outlets_;
    };

    class HospitalClient final : public Client
    {
        public:
            //* Создание и копирование

            HospitalClient(std::string id, std::string name, common::Address address, common::ContactInfo contacts,
                           common::Money credit_limit, int beds_count, bool is_state_funded);

            //* Методы

            [[nodiscard]] std::string      category           () const override;
            [[nodiscard]] int              payment_delay_days () const noexcept override;

            [[nodiscard]] common::Quantity monthly_need       (int packs_per_bed) const;

        private:
            //* Поля

            int  beds_count_;
            bool is_state_funded_;
    };

    class WholesalerClient final : public Client
    {
        public:
            //* Создание и копирование

            WholesalerClient(std::string id, std::string name, common::Address address, common::ContactInfo contacts,
                             common::Money credit_limit, common::Money min_order_total);

            //* Методы

            [[nodiscard]] std::string   category           () const override;
            [[nodiscard]] int           payment_delay_days () const noexcept override;
            [[nodiscard]] common::Money min_order_total    () const noexcept override;

            void                        add_region         (std::string region);
            [[nodiscard]] bool          serves_region      (const std::string& region) const noexcept;

        private:
            //* Поля

            std::vector<std::string> regions_;
            common::Money            min_order_total_;
    };
}
