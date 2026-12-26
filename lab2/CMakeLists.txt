#* 3.28 - версия из Ubuntu 24.04, на ней проверяется CI
cmake_minimum_required(VERSION 3.28...3.31)

project(lab2
        VERSION 1.0
        LANGUAGES CXX
        DESCRIPTION "Лабораторная работа №2 по дисциплине ППОИС"
)

#* Без расширений GNU: -std=c++20, а не gnu++20
set(CMAKE_CXX_EXTENSIONS OFF)
#* compile_commands.json нужен clangd и clang-tidy
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin/$<CONFIG>")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib/$<CONFIG>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib/$<CONFIG>")

set(LAB2_CXX_STANDARD "cxx_std_20" CACHE STRING "Стандарт C++")

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")

include(Warnings)
include(Coverage)
include(BuildTypes)
include(PrintFlags)
include(Docs)
include(GNUInstallDirs)

enable_testing()

add_subdirectory(src)
add_subdirectory(cli)
add_subdirectory(tests)

lab2_add_coverage_report(unit_tests main)

#* В конце функция читает свойства целей
if(LAB2_PRINT_FLAGS)
    lab2_print_flags(domain cli main unit_tests)
endif()
