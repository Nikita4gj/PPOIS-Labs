include_guard(GLOBAL)

include(BuildTypes)

#* У GCC и Clang разные инструменты и разный формат сырых данных, поэтому
#* ветки независимы, но наружу обе отдают один набор имён:
#*   LAB1_COVERAGE_SUPPORTED     - FALSE, если компилятор не поддержан
#*   LAB1_COVERAGE_JSON          - сводка, её пишет отчёт, читает CoverageCheck
#*   LAB1_COVERAGE_INSTR         - формат сводки: gcovr или llvm
#*   LAB1_COVERAGE_COMMAND       - команды цели отчёта
#*   LAB1_COVERAGE_CLEAN_COMMAND - чем удалить данные прошлого прогона
#*   LAB1_COVERAGE_TEST_ENV      - окружение прогона тестов, может быть пустым
set(LAB1_COVERAGE_SUPPORTED TRUE)
set(LAB1_COVERAGE_DIR ${PROJECT_BINARY_DIR}/coverage)
set(LAB1_COVERAGE_JSON ${LAB1_COVERAGE_DIR}/coverage_summary.json)

#* Курс требует покрытие больше 90%. Порог проверяется для каждого файла
set(LAB1_COVERAGE_MIN "90")
#* Не проверяются по порогу, пути от корня проекта. Меню лежит в cli/ и в отчёт не входит
set(LAB1_COVERAGE_EXEMPT "")

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    set(LAB1_COVERAGE_INSTR "gcovr")
    #* -fprofile-abs-path пишет в .gcno абсолютные пути. Без него там лежат
    #* пути от каталога компиляции, и gcovr не находит по ним исходники
    set(LAB1_COVERAGE_FLAGS --coverage -fprofile-abs-path)

    #* Фильтры относительные, gcovr считает их от текущего каталога процесса
    #* (его задаёт WORKING_DIRECTORY цели). Абсолютные не годятся: путь уходит
    #* в регулярку без экранирования, и «+» или «(» в нём дают пустой отчёт
    set(LAB1_GCOVR_ARGS
        "-f" "src/"
        #* Ограничивает обход дерева до запуска gcov
        "--exclude-directories" ".*_deps.*"
        #* Путь идёт только после --json-summary: у --json-summary-pretty
        #* аргумента нет, и путь после него gcovr прочитал бы как каталог поиска
        "--json-summary" ${LAB1_COVERAGE_JSON}
        "--json-summary-pretty"
        #* С любым другим отчётом текстовый сам не печатается
        "--txt"
    )

    set(LAB1_COVERAGE_COMMAND
        #* Каталог под сводку gcovr сам не создаёт
        COMMAND ${CMAKE_COMMAND} -E make_directory ${LAB1_COVERAGE_DIR}
        COMMAND gcovr -r ${PROJECT_SOURCE_DIR} ${LAB1_GCOVR_ARGS}
    )

    #* .gcda лежат рядом с объектниками, одной директории для них нет
    set(LAB1_COVERAGE_CLEAN_COMMAND find ${PROJECT_BINARY_DIR} -name "*.gcda" -delete)

elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
    set(LAB1_COVERAGE_INSTR "llvm")
    set(LAB1_COVERAGE_FLAGS -fprofile-instr-generate -fcoverage-mapping)

    set(LAB1_PROFRAW_DIR   ${LAB1_COVERAGE_DIR}/raw)
    set(LAB1_PROFDATA_FILE ${LAB1_COVERAGE_DIR}/report.profdata)

    #* Общие аргументы report и export. Карта покрытия лежит в бинарниках,
    #* поэтому каждый нужен отдельным -object. Пути в конце ограничивают
    #* отчёт нашими исходниками
    set(LAB1_LLVM_ARGS
        $<TARGET_FILE:unit_tests>
        -object $<TARGET_FILE:main>
        -instr-profile=${LAB1_PROFDATA_FILE}
        ${PROJECT_SOURCE_DIR}/src
    )

    #* Вложенных списков в CMake нет: обычные «;» внутри -DCMD разрезали бы
    #* его на отдельные аргументы. $<SEMICOLON> становится «;» при генерации,
    #* когда аргументы уже разделены
    list(JOIN LAB1_LLVM_ARGS "$<SEMICOLON>" llvm_args)

    #* merge переводит .profraw в .profdata, сырые llvm-cov не читает.
    #* У export нет опции файла, только stdout, отсюда RunCmd.cmake
    set(LAB1_COVERAGE_COMMAND
        COMMAND llvm-profdata merge ${LAB1_PROFRAW_DIR} -o ${LAB1_PROFDATA_FILE}
        COMMAND llvm-cov report ${LAB1_LLVM_ARGS}
        COMMAND ${CMAKE_COMMAND}
        -DOUT=${LAB1_COVERAGE_JSON}
        "-DCMD=llvm-cov$<SEMICOLON>export$<SEMICOLON>-summary-only$<SEMICOLON>${llvm_args}"
        -P ${PROJECT_SOURCE_DIR}/cmake/RunCmd.cmake
    )

    set(LAB1_COVERAGE_CLEAN_COMMAND ${CMAKE_COMMAND} -E rm -rf ${LAB1_PROFRAW_DIR})

    #* %p подставляет pid: каждый тест-кейс идёт отдельным процессом,
    #* и без шаблона следующий перезаписал бы файл предыдущего
    set(LAB1_COVERAGE_TEST_ENV "LLVM_PROFILE_FILE=${LAB1_PROFRAW_DIR}/cov-%p.profraw")
else()
    set(LAB1_COVERAGE_SUPPORTED FALSE)
    message(WARNING "Покрытие не поддержано для ${CMAKE_CXX_COMPILER_ID}")

endif()

#* На цель, а не глобальным флагом конфигурации: чужой код инструментировать
#* не нужно, а под clang в профиль попадает main из gtest
function(lab1_enable_coverage target)
    target_compile_options(${target} PUBLIC $<$<CONFIG:Coverage>:${LAB1_COVERAGE_FLAGS}>)
    target_link_options(${target} PUBLIC $<$<CONFIG:Coverage>:${LAB1_COVERAGE_FLAGS}>)
endfunction()

#* Аргументы - цели, чьи бинарники нужны отчёту
function(lab1_add_coverage_report)
    #* Цель создаётся и без поддержки, иначе пресет coverage-report упал бы
    #* на «unknown target» вместо понятной причины
    if(NOT LAB1_COVERAGE_SUPPORTED)
        add_custom_target(coverage-report
            COMMAND ${CMAKE_COMMAND} -E echo "Покрытие не поддержано для ${CMAKE_CXX_COMPILER_ID}"
            COMMAND ${CMAKE_COMMAND} -E false
        )
        return()
    endif()

    foreach(dep IN LISTS ARGN)
        if(NOT TARGET ${dep})
            message(FATAL_ERROR "Переданная зависимость \"${dep}\" не является целью")
        endif()
    endforeach()

    #* Без VERBATIM «;» в -DEXEMPT и -DCMD дойдёт до оболочки и оборвёт команду
    add_custom_target(coverage-report
        ${LAB1_COVERAGE_COMMAND}
        COMMAND ${CMAKE_COMMAND}
        -DMIN=${LAB1_COVERAGE_MIN}
        -DJSON=${LAB1_COVERAGE_JSON}
        -DFORMAT=${LAB1_COVERAGE_INSTR}
        "-DEXEMPT=${LAB1_COVERAGE_EXEMPT}"
        -DSOURCE_DIR=${PROJECT_SOURCE_DIR}
        -P ${PROJECT_SOURCE_DIR}/cmake/CoverageCheck.cmake
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        VERBATIM
    )

    add_dependencies(coverage-report ${ARGN})
endfunction()
