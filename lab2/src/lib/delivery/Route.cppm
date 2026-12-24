module;

#include <string>
#include <vector>

export module lab2.delivery.Route;

import lab2.common.Address;

export namespace lab2::delivery {
    class Route
    {
        public:
            //* Создание и копирование

            Route(common::Address from, common::Address to, int distance_km);

            //* Доступ

            [[nodiscard]] int distance_km() const noexcept { return distance_km_; }

            //* Методы

            void                      add_stop     (common::Address stop, int extra_km);
            [[nodiscard]] int         travel_hours () const noexcept;
            [[nodiscard]] bool        is_local     () const noexcept;
            [[nodiscard]] std::string to_string    () const;

        private:
            //* Поля

            common::Address              from_;
            common::Address              to_;
            int                          distance_km_;
            std::vector<common::Address> stops_;
    };
}
