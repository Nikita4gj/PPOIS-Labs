#* 3.28 - первая версия, где модули C++20 (FILE_SET CXX_MODULES) поддержаны
#* без экспериментальных флагов
cmake_minimum_required(VERSION 3.28...3.31)

project(lab1
        VERSION 1.0
        LANGUAGES CXX
        DESCRIPTION "Лабораторная работа №1 по дисциплине ППОИС"
)

#* Без расширений GNU: -std=c++20, а не gnu++20
set(CMAKE_CXX_EXTENSIONS OFF)
#* compile_commands.json нужен clangd и clang-tidy
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin/$<CONFIG>")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib/$<CONFIG>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib/$<CONFIG>")

set(LAB1_CXX_STANDARD "cxx_std_20" CACHE STRING "Стандарт C++")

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

lab1_add_coverage_report(unit_tests main)

#* В конце функция читает свойства целей
if(LAB1_PRINT_FLAGS)
    lab1_print_flags(domain main unit_tests)
endif()
