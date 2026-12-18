include(FetchContent)
FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.18.0
    #* SYSTEM: заголовки идут как системные, наши -Wall -Werror их не трогают
    SYSTEM)
FetchContent_MakeAvailable(googletest)

add_executable(unit_tests
    helpers/test_data.cpp

    errors_tests/Errors_tests.cpp

    common_tests/Address_tests.cpp
    common_tests/ContactInfo_tests.cpp
    common_tests/DatePeriod_tests.cpp
    common_tests/Date_tests.cpp
    common_tests/DocumentNumerator_tests.cpp
    common_tests/Money_tests.cpp
    common_tests/Quantity_tests.cpp

    catalog_tests/ActiveSubstance_tests.cpp
    catalog_tests/DosageForm_tests.cpp
    catalog_tests/DrugCatalog_tests.cpp
    catalog_tests/Drug_tests.cpp
    catalog_tests/Manufacturer_tests.cpp

    quality_tests/BatchRecall_tests.cpp
    quality_tests/Batch_tests.cpp
    quality_tests/License_tests.cpp
    quality_tests/QualityCertificate_tests.cpp

    clients_tests/ClientRegistry_tests.cpp
    clients_tests/Client_tests.cpp
    clients_tests/Contract_tests.cpp
    clients_tests/CreditLimit_tests.cpp

    staff_tests/Employee_tests.cpp
    staff_tests/Payroll_tests.cpp
    staff_tests/StaffRegistry_tests.cpp

    warehouse_tests/InventoryCheck_tests.cpp
    warehouse_tests/StockItem_tests.cpp
    warehouse_tests/StorageZone_tests.cpp
    warehouse_tests/TemperatureLog_tests.cpp
    warehouse_tests/Warehouse_tests.cpp

    sales_tests/Discount_tests.cpp
    sales_tests/OrderDesk_tests.cpp
    sales_tests/OrderItem_tests.cpp
    sales_tests/Order_tests.cpp
    sales_tests/PriceList_tests.cpp
    sales_tests/ProductReturn_tests.cpp

    finance_tests/Accounting_tests.cpp
    finance_tests/BankAccount_tests.cpp
    finance_tests/Invoice_tests.cpp
    finance_tests/Payment_tests.cpp
    finance_tests/TaxCalculator_tests.cpp

    delivery_tests/DeliveryService_tests.cpp
    delivery_tests/Route_tests.cpp
    delivery_tests/Shipment_tests.cpp
    delivery_tests/Vehicle_tests.cpp

    company_tests/CompanyReport_tests.cpp
    company_tests/PharmaCompany_tests.cpp

    cli_tests/Menu_tests.cpp
)

#* Меню проверяется тестом на строковых потоках, поэтому его файлы собираются и здесь
target_sources(unit_tests
    PRIVATE
        FILE_SET CXX_MODULES
        BASE_DIRS
            ${CMAKE_CURRENT_SOURCE_DIR}
            ${PROJECT_SOURCE_DIR}/cli
        FILES
            helpers/test_data.cppm
            ${PROJECT_SOURCE_DIR}/cli/ConsoleReader.cppm
            ${PROJECT_SOURCE_DIR}/cli/demo_data.cppm
            ${PROJECT_SOURCE_DIR}/cli/Menu.cppm
    PRIVATE
        ${PROJECT_SOURCE_DIR}/cli/ConsoleReader.cpp
        ${PROJECT_SOURCE_DIR}/cli/demo_data.cpp
        ${PROJECT_SOURCE_DIR}/cli/Menu.cpp
)

target_link_libraries(unit_tests PRIVATE GTest::gtest_main lab2::domain)

#* Данные покрытия накапливаются между прогонами: .gcda складывают счётчики,
#* .profraw остаются от прошлых pid. ctest сам выполнит тест с FIXTURES_SETUP
#* перед теми, у кого стоит FIXTURES_REQUIRED
if(LAB2_COVERAGE_SUPPORTED)
    add_test(NAME coverage-clean COMMAND ${LAB2_COVERAGE_CLEAN_COMMAND})

    set_tests_properties(coverage-clean PROPERTIES
        FIXTURES_SETUP coverage-data
    )

    set(LAB2_TEST_PROPERTIES PROPERTIES FIXTURES_REQUIRED coverage-data)

    #* Окружение здесь, а не в пресете: путь к сырым данным живёт
    #* в одном месте, в Coverage.cmake
    if(LAB2_COVERAGE_TEST_ENV)
        list(APPEND LAB2_TEST_PROPERTIES ENVIRONMENT "${LAB2_COVERAGE_TEST_ENV}")
    endif()
endif()

include(GoogleTest)

#* PRE_TEST: список тестов строится перед прогоном. В POST_BUILD файл
#* со списком не зависит от конфигурации, и последняя сборка его перезатирает
gtest_discover_tests(unit_tests DISCOVERY_MODE PRE_TEST
    ${LAB2_TEST_PROPERTIES}
)
