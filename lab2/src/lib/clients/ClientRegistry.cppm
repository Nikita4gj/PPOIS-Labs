module;

#include <memory>
#include <string>
#include <vector>

export module lab2.clients.ClientRegistry;

import lab2.clients.Client;
import lab2.common.Money;
import lab2.common.Date;

export namespace lab2::clients {
    //* Владеет клиентами. Заказы держат на них указатели, поэтому удаления клиентов здесь нет
    class ClientRegistry
    {
        public:
            //* Доступ

            [[nodiscard]] const std::vector<std::unique_ptr<Client>>& clients() const noexcept { return clients_; }

            //* Методы

            void                                     add                     (std::unique_ptr<Client> client);
            [[nodiscard]] bool                       contains                (const std::string& id) const noexcept;

            //* const относится к списку, а сам клиент не константный: заказ меняет его кредит
            [[nodiscard]] Client&                    find                    (const std::string& id) const;
            [[nodiscard]] common::Money              total_debt              () const;
            [[nodiscard]] std::vector<const Client*> with_expiring_contracts (common::Date today, int days) const;

        private:
            //* Поля

            std::vector<std::unique_ptr<Client>> clients_;
    };
}
