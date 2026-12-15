include(FetchContent)
FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.18.0
    #* SYSTEM: заголовки идут как системные, наши -Wall -Werror их не трогают
    SYSTEM)
FetchContent_MakeAvailable(googletest)

add_executable(unit_tests
    vector_tests/construction_test.cpp
    vector_tests/geometry_test.cpp
    vector_tests/arithmetic_test.cpp
    vector_tests/cross_product_test.cpp
    vector_tests/comparison_test.cpp
    vector_tests/stream_test.cpp

    polynomial_tests/construction_test.cpp
    polynomial_tests/coefficient_test.cpp
    polynomial_tests/arithmetic_test.cpp
    polynomial_tests/division_test.cpp
    polynomial_tests/evaluation_test.cpp
    polynomial_tests/stream_test.cpp
)

target_sources(unit_tests
    PUBLIC
        FILE_SET CXX_MODULES
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
        FILES
            test_helpers.cppm
)

target_link_libraries(unit_tests PRIVATE GTest::gtest_main lab1::domain)

#* Данные покрытия накапливаются между прогонами: .gcda складывают счётчики,
#* .profraw остаются от прошлых pid. ctest сам выполнит тест с FIXTURES_SETUP
#* перед теми, у кого стоит FIXTURES_REQUIRED
if(LAB1_COVERAGE_SUPPORTED)
    add_test(NAME coverage-clean COMMAND ${LAB1_COVERAGE_CLEAN_COMMAND})

    set_tests_properties(coverage-clean PROPERTIES
        FIXTURES_SETUP coverage-data
    )

    set(LAB1_TEST_PROPERTIES PROPERTIES FIXTURES_REQUIRED coverage-data)

    #* Окружение здесь, а не в пресете: путь к сырым данным живёт
    #* в одном месте, в Coverage.cmake
    if(LAB1_COVERAGE_TEST_ENV)
        list(APPEND LAB1_TEST_PROPERTIES ENVIRONMENT "${LAB1_COVERAGE_TEST_ENV}")
    endif()
endif()

include(GoogleTest)

#* PRE_TEST: список тестов строится перед прогоном. В POST_BUILD файл
#* со списком не зависит от конфигурации, и последняя сборка его перезатирает
gtest_discover_tests(unit_tests DISCOVERY_MODE PRE_TEST
    ${LAB1_TEST_PROPERTIES}
)
