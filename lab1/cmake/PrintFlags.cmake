include_guard(GLOBAL)

include(TargetOptions)

option(LAB1_PRINT_FLAGS "Печатать конфигурацию сборки при настройке" ON)

#* Вызывать в конце корневого CMakeLists: функция читает свойства целей,
#* значит цели к этому моменту должны существовать
function(lab1_print_flags)
    if(CMAKE_CONFIGURATION_TYPES)
        set(configs ${CMAKE_CONFIGURATION_TYPES})
    else()
        set(configs ${CMAKE_BUILD_TYPE})
    endif()

    message(STATUS "")
    message(STATUS "=============== LAB1: конфигурация сборки ===============")
    message(STATUS "Компилятор:       ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
    message(STATUS "Исполняемый файл: ${CMAKE_CXX_COMPILER}")
    message(STATUS "Расширения GNU:   ${CMAKE_CXX_EXTENSIONS}")
    message(STATUS "Генератор:        ${CMAKE_GENERATOR}")
    message(STATUS "Каталог сборки:   ${PROJECT_BINARY_DIR}")

    if(CMAKE_CONFIGURATION_TYPES)
        list(JOIN CMAKE_CONFIGURATION_TYPES " " configs_line)
        message(STATUS "Конфигурации:     ${configs_line}")
    else()
        message(STATUS "Тип сборки:       ${CMAKE_BUILD_TYPE}")
    endif()

    message(STATUS "--- Флаги компиляции ---")
    message(STATUS "  общие:          ${CMAKE_CXX_FLAGS}")

    foreach(cfg IN LISTS configs)
        #* CMAKE_CXX_FLAGS_COVERAGE, а не ..._Coverage
        string(TOUPPER ${cfg} cfg_upper)
        message(STATUS "  ${cfg}:")
        message(STATUS "      ${CMAKE_CXX_FLAGS_${cfg_upper}}")
    endforeach()

    message(STATUS "--- Опции проекта ---")
    message(STATUS "  LAB1_WARNINGS_AS_ERRORS: ${LAB1_WARNINGS_AS_ERRORS}")
    message(STATUS "  LAB1_PRINT_FLAGS:        ${LAB1_PRINT_FLAGS}")

    message(STATUS "--- Покрытие ---")

    if(LAB1_COVERAGE_SUPPORTED)
        list(JOIN LAB1_COVERAGE_COMMAND " " coverage_line)
        list(JOIN LAB1_COVERAGE_CLEAN_COMMAND " " clean_line)

        message(STATUS "  отчёт:          ${coverage_line}")
        message(STATUS "  очистка:        ${clean_line}")
        message(STATUS "  окружение:      ${LAB1_COVERAGE_TEST_ENV}")
    else()
        message(STATUS "  не поддержано для ${CMAKE_CXX_COMPILER_ID}")
    endif()

    #* Генераторные выражения печатаются как есть: на этапе настройки они
    #* не вычислены, итоговые флаги смотреть в compile_commands.json
    foreach(target IN LISTS ARGN)
        if(NOT TARGET ${target})
            message(WARNING "lab1_print_flags: цели ${target} не существует")
            continue()
        endif()

        message(STATUS "--- Цель ${target} ---")

        foreach(property COMPILE_FEATURES COMPILE_OPTIONS LINK_OPTIONS LINK_LIBRARIES)
            get_target_options(${target} ${property} own inherited)

            if(NOT own AND NOT inherited)
                continue()
            endif()

            message(STATUS "  ${property}:")

            if(own)
                list(JOIN own " " own_line)
                message(STATUS "      своё:         ${own_line}")
            endif()

            if(inherited)
                list(JOIN inherited " " inherited_line)
                message(STATUS "      от библиотек: ${inherited_line}")
            endif()
        endforeach()
    endforeach()

    message(STATUS "==========================================================")
    message(STATUS "")
endfunction()
