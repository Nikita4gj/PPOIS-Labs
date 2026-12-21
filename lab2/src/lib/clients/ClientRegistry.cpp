module;

#include <utility>
#include <format>
#include <memory>
#include <string>
#include <vector>

module lab2.clients.ClientRegistry;

import lab2.clients.Client;
import lab2.errors.Errors;
import lab2.common.Money;
import lab2.common.Date;

namespace lab2::clients {
    void ClientRegistry::add(std::unique_ptr<Client> client)
    {
        errors::require(client != nullptr, "Нельзя добавить пустого клиента");

        if(contains(client->id()))
            throw errors::DuplicateError(std::format("Клиент {} уже зарегистрирован", client->id()));

        clients_.push_back(std::move(client));
    }

    bool ClientRegistry::contains(const std::string& id) const noexcept
    {
        for(const auto& client : clients_)
        {
            if(client->id() == id)
                return true;
        }

        return false;
    }

    Client& ClientRegistry::find(const std::string& id) const
    {
        for(const auto& client : clients_)
        {
            if(client->id() == id)
                return *client;
        }

        throw errors::NotFoundError(std::format("Клиента {} нет", id));
    }

    common::Money ClientRegistry::total_debt() const
    {
        common::Money total;

        for(const auto& client : clients_)
            total += client->credit().used();

        return total;
    }

    std::vector<const Client*> ClientRegistry::with_expiring_contracts(common::Date today, int days) const
    {
        std::vector<const Client*> result;

        for(const auto& client : clients_)
        {
            if(client->needs_new_contract(today, days))
                result.push_back(client.get());
        }

        return result;
    }
}
