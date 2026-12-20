module;

#include <string_view>
#include <memory>
#include <string>
#include <vector>

export module lab2.catalog.DrugCatalog;

import lab2.catalog.Drug;

export namespace lab2::catalog {
    //* Владеет препаратами. Остальные модули держат на них указатели, поэтому каталог живёт дольше всех
    class DrugCatalog
    {
        public:
            //* Доступ

            [[nodiscard]] const std::vector<std::unique_ptr<Drug>>& drugs() const noexcept { return drugs_; }

            //* Методы

            void                                   add            (std::unique_ptr<Drug> drug);
            [[nodiscard]] bool                     contains       (const std::string& sku)   const noexcept;
            [[nodiscard]] const Drug&              find           (const std::string& sku)   const;
            [[nodiscard]] std::vector<const Drug*> find_analogs   (const Drug& drug)         const;
            [[nodiscard]] std::vector<const Drug*> search_by_name (std::string_view part)    const;

        private:
            //* Поля

            std::vector<std::unique_ptr<Drug>> drugs_;
    };
}
