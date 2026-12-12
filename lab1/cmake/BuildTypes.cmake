include_guard(GLOBAL)

get_property(is_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)

#* Мультиконфиг (Ninja Multi-Config) выбирает конфигурацию при сборке,
#* одиночный генератор при настройке
if(is_multi_config)
    set(CMAKE_CONFIGURATION_TYPES Debug Release Asan Coverage)
elseif(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Тип сборки" FORCE)
endif()

set(CMAKE_CXX_FLAGS_DEBUG "-g3 -O0")
set(CMAKE_CXX_FLAGS_RELEASE "-O2 -DNDEBUG")
set(CMAKE_CXX_FLAGS_ASAN "-Og -g -fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all")
set(CMAKE_CXX_FLAGS_COVERAGE "-O0 -g")

#* gcc 14 из Ubuntu 24.04 (раннер CI) на LTO вместе с модулями падает
#* с internal compiler error в lto1. На gcc 16 и clang LTO собирается
#if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 15)
#   set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE OFF)
#else()
#    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)
#endif()
