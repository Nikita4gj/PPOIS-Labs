module;

#include <cstddef>
#include <utility>
#include <format>
#include <string>

module lab2.clients.Client;

import lab2.common.ContactInfo;
import lab2.clients.Contract;
import lab2.common.Quantity;
import lab2.quality.License;
import lab2.common.Address;
import lab2.errors.Errors;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.common.Date;

namespace lab2::clients {
    namespace {
        //* Отсрочка оплаты в днях
        constexpr int PHARMACY_DELAY       = 14;
        constexpr int LARGE_CHAIN_DELAY    = 30;
        constexpr int HOSPITAL_DELAY       = 30;
        constexpr int STATE_HOSPITAL_DELAY = 60;
        constexpr int WHOLESALER_DELAY     = 45;

        constexpr std::size_t LARGE_CHAIN_OUTLETS = 5;
    }

    Client::Client(std::string id, std::string name, common::Address address, common::ContactInfo contacts, common::Money credit_limit)
        : id_(std::move(id)),
          name_(std::move(name)),
          address_(std::move(address)),
          contacts_(std::move(contacts)),
          credit_(credit_limit)
    {
        errors::require(!id_.empty() && !name_.empty(), "У клиента должны быть код и название");
    }

    common::Money Client::min_order_total() const noexcept
    {
        return common::Money();
    }

    void Client::add_license(quality::License license)
    {
        licenses_.push_back(std::move(license));
    }

    bool Client::has_license(catalog::LicenseKind kind, common::Date today) const noexcept
    {
        for(const quality::License& license : licenses_)
        {
            if(license.covers(kind, today))
                return true;
        }

        return false;
    }

    void Client::ensure_may_buy(const catalog::Drug& drug, common::Date today) const
    {
        const auto required_license = drug.required_license();

        if(!required_license.has_value())
            return;

        if(!has_license(*required_license, today))
            throw errors::LicenseError(std::format("У клиента «{}» нет действующей лицензии: {}", name_, catalog::to_string(*required_license)));
    }

    void Client::sign_contract(Contract contract)
    {
        contract_ = std::move(contract);
    }

    const Contract& Client::active_contract(common::Date today) const
    {
        if(!contract_.has_value() || !contract_->is_active(today))
            throw errors::ContractError(std::format("С клиентом «{}» нет действующего договора", name_));

        return *contract_;
    }

    bool Client::needs_new_contract(common::Date today, int days) const noexcept
    {
        if(!contract_.has_value() || !contract_->is_active(today))
            return true;

        return contract_->is_expiring_soon(today, days);
    }

    void Client::take_credit(common::Money amount)
    {
        credit_.take(amount);
    }

    void Client::repay_credit(common::Money amount)
    {
        credit_.repay(amount);
    }

    std::string PharmacyClient::category() const
    {
        return "аптека";
    }

    int PharmacyClient::payment_delay_days() const noexcept
    {
        return is_large_chain() ? LARGE_CHAIN_DELAY : PHARMACY_DELAY;
    }

    void PharmacyClient::open_outlet(common::Address outlet)
    {
        for(const common::Address& existing : outlets_)
        {
            if(existing == outlet)
                throw errors::DuplicateError(std::format("Точка по адресу {} уже открыта", outlet.to_string()));
        }

        outlets_.push_back(std::move(outlet));
    }

    bool PharmacyClient::has_outlet_in(const std::string& city) const noexcept
    {
        for(const common::Address& outlet : outlets_)
        {
            if(outlet.city() == city)
                return true;
        }

        return false;
    }

    bool PharmacyClient::is_large_chain() const noexcept
    {
        return outlets_.size() >= LARGE_CHAIN_OUTLETS;
    }

    HospitalClient::HospitalClient(std::string id, std::string name, common::Address address, common::ContactInfo contacts,
                                   common::Money credit_limit, int beds_count, bool is_state_funded)
        : Client(std::move(id), std::move(name), std::move(address), std::move(contacts), credit_limit),
          beds_count_(beds_count),
          is_state_funded_(is_state_funded)
    {
        errors::require(beds_count > 0, "В больнице должна быть хотя бы одна койка");
    }

    std::string HospitalClient::category() const
    {
        return "больница";
    }

    //* Бюджетные больницы ждут финансирования, поэтому платят позже
    int HospitalClient::payment_delay_days() const noexcept
    {
        return is_state_funded_ ? STATE_HOSPITAL_DELAY : HOSPITAL_DELAY;
    }

    common::Quantity HospitalClient::monthly_need(int packs_per_bed) const
    {
        const int max_packs_per_bed = common::Quantity::MAX_PACKS / beds_count_;
        errors::require(packs_per_bed >= 0 && packs_per_bed <= max_packs_per_bed, "Недопустимая норма упаковок на койку");

        return common::Quantity(beds_count_ * packs_per_bed);
    }

    WholesalerClient::WholesalerClient(std::string id, std::string name, common::Address address, common::ContactInfo contacts,
                                       common::Money credit_limit, common::Money min_order_total)
        : Client(std::move(id), std::move(name), std::move(address), std::move(contacts), credit_limit),
          min_order_total_(min_order_total)
    {
        errors::require(min_order_total.is_positive(), "Минимальная сумма заказа должна быть больше нуля");
    }

    std::string WholesalerClient::category() const
    {
        return "оптовик";
    }

    int WholesalerClient::payment_delay_days() const noexcept
    {
        return WHOLESALER_DELAY;
    }

    common::Money WholesalerClient::min_order_total() const noexcept
    {
        return min_order_total_;
    }

    void WholesalerClient::add_region(std::string region)
    {
        errors::require(!region.empty(), "Название региона не должно быть пустым");

        if(serves_region(region))
            throw errors::DuplicateError(std::format("Регион {} уже обслуживается", region));

        regions_.push_back(std::move(region));
    }

    bool WholesalerClient::serves_region(const std::string& region) const noexcept
    {
        for(const std::string& served : regions_)
        {
            if(served == region)
                return true;
        }

        return false;
    }
}
