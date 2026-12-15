add_library(domain)
add_library(lab1::domain ALIAS domain)

#* Поиск модулей глобально выключен (CMakeLists.txt), но этой цели он нужен:
#* без сканирования реализующая единица модуля и её потребители соберутся без
#* -fmodules-ts и import не поймут.
set_target_properties(domain PROPERTIES CXX_SCAN_FOR_MODULES ON)

#* Интерфейсные единицы модулей. CMake собирает из них BMI и отдаёт тем, кто
#* линкует domain, поэтому import работает и в main, и в тестах
target_sources(domain
    PUBLIC
        FILE_SET CXX_MODULES
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/lib
        FILES
            lib/vector/Vector.cppm
            lib/polynomial/Polynomial.cppm
    PRIVATE
        lib/vector/Vector.cpp
        lib/polynomial/Polynomial.cpp
        lib/polynomial/polynomial_stream.cpp
)

lab1_add_warnings(domain)
lab1_enable_coverage(domain)

target_compile_features(domain PUBLIC ${LAB1_CXX_STANDARD})
