#* Библиотека домена. О меню и тестах она не знает, это они зависят от неё
#* OBJECT, а не STATIC: при LTO ссылка на vtable из модуля слабая, и ради неё линкер
#* не достаёт объектник из архива. Без архива в сборку попадают все объектники
add_library(domain OBJECT)
add_library(lab2::domain ALIAS domain)

#* Интерфейсы модулей: CMake собирает их первыми и отдаёт тем, кто линкует domain,
#* поэтому import работает и в меню, и в тестах
target_sources(domain
    PUBLIC
        FILE_SET CXX_MODULES
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/lib
        FILES
            lib/errors/Errors.cppm

            lib/common/Address.cppm
            lib/common/ContactInfo.cppm
            lib/common/Date.cppm
            lib/common/DatePeriod.cppm
            lib/common/DocumentNumerator.cppm
            lib/common/Money.cppm
            lib/common/Quantity.cppm

            lib/catalog/ActiveSubstance.cppm
            lib/catalog/DosageForm.cppm
            lib/catalog/Drug.cppm
            lib/catalog/DrugCatalog.cppm
            lib/catalog/Manufacturer.cppm

            lib/quality/Batch.cppm
            lib/quality/BatchRecall.cppm
            lib/quality/License.cppm
            lib/quality/QualityCertificate.cppm

            lib/clients/Client.cppm
            lib/clients/ClientRegistry.cppm
            lib/clients/Contract.cppm
            lib/clients/CreditLimit.cppm

            lib/staff/Employee.cppm
            lib/staff/Payroll.cppm
            lib/staff/StaffRegistry.cppm

            lib/warehouse/InventoryCheck.cppm
            lib/warehouse/Reservation.cppm
            lib/warehouse/StockItem.cppm
            lib/warehouse/StorageZone.cppm
            lib/warehouse/TemperatureLog.cppm
            lib/warehouse/Warehouse.cppm

            lib/sales/Discount.cppm
            lib/sales/Order.cppm
            lib/sales/OrderDesk.cppm
            lib/sales/OrderItem.cppm
            lib/sales/PriceList.cppm
            lib/sales/ProductReturn.cppm

            lib/finance/Accounting.cppm
            lib/finance/BankAccount.cppm
            lib/finance/Invoice.cppm
            lib/finance/Payment.cppm
            lib/finance/Refund.cppm
            lib/finance/TaxCalculator.cppm

            lib/delivery/DeliveryService.cppm
            lib/delivery/Route.cppm
            lib/delivery/Shipment.cppm
            lib/delivery/Vehicle.cppm

            lib/company/CompanyReport.cppm
            lib/company/PharmaCompany.cppm
    PRIVATE
        lib/errors/Errors.cpp

        lib/common/Address.cpp
        lib/common/ContactInfo.cpp
        lib/common/Date.cpp
        lib/common/DatePeriod.cpp
        lib/common/DocumentNumerator.cpp
        lib/common/Money.cpp
        lib/common/Quantity.cpp

        lib/catalog/ActiveSubstance.cpp
        lib/catalog/DosageForm.cpp
        lib/catalog/Drug.cpp
        lib/catalog/DrugCatalog.cpp
        lib/catalog/Manufacturer.cpp

        lib/quality/Batch.cpp
        lib/quality/BatchRecall.cpp
        lib/quality/License.cpp
        lib/quality/QualityCertificate.cpp

        lib/clients/Client.cpp
        lib/clients/ClientRegistry.cpp
        lib/clients/Contract.cpp
        lib/clients/CreditLimit.cpp

        lib/staff/Employee.cpp
        lib/staff/Payroll.cpp
        lib/staff/StaffRegistry.cpp

        lib/warehouse/InventoryCheck.cpp
        lib/warehouse/Reservation.cpp
        lib/warehouse/StockItem.cpp
        lib/warehouse/StorageZone.cpp
        lib/warehouse/TemperatureLog.cpp
        lib/warehouse/Warehouse.cpp

        lib/sales/Discount.cpp
        lib/sales/Order.cpp
        lib/sales/OrderDesk.cpp
        lib/sales/OrderItem.cpp
        lib/sales/PriceList.cpp
        lib/sales/ProductReturn.cpp

        lib/finance/Accounting.cpp
        lib/finance/BankAccount.cpp
        lib/finance/Invoice.cpp
        lib/finance/Payment.cpp
        lib/finance/Refund.cpp
        lib/finance/TaxCalculator.cpp

        lib/delivery/DeliveryService.cpp
        lib/delivery/Route.cpp
        lib/delivery/Shipment.cpp
        lib/delivery/Vehicle.cpp

        lib/company/CompanyReport.cpp
        lib/company/PharmaCompany.cpp
)

lab2_add_warnings(domain)
lab2_enable_coverage(domain)

target_compile_features(domain PUBLIC ${LAB2_CXX_STANDARD})
