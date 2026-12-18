include_guard(GLOBAL)

include(BuildTypes)

#* У GCC и Clang разные инструменты и разный формат сырых данных, поэтому
#* ветки независимы, но наружу обе отдают один набор имён:
#*   LAB2_COVERAGE_SUPPORTED     - FALSE, если компилятор не поддержан
#*   LAB2_COVERAGE_JSON          - сводка, её пишет отчёт, читает CoverageCheck
#*   LAB2_COVERAGE_INSTR         - формат сводки: gcovr или llvm
#*   LAB2_COVERAGE_COMMAND       - команды цели отчёта
#*   LAB2_COVERAGE_CLEAN_COMMAND - чем удалить данные прошлого прогона
#*   LAB2_COVERAGE_TEST_ENV      - окружение прогона тестов, может быть пустым
set(LAB2_COVERAGE_SUPPORTED TRUE)
set(LAB2_COVERAGE_DIR ${PROJECT_BINARY_DIR}/coverage)
set(LAB2_COVERAGE_JSON ${LAB2_COVERAGE_DIR}/coverage_summary.json)

#* Курс требует покрытие больше 90%. Порог проверяется для каждого файла
set(LAB2_COVERAGE_MIN "90")
#* Файлы, которые не проверяются по порогу, пути от корня проекта. GCC 16 приписывает
#* этим интерфейсам строки из деструкторов std::string и std::vector: кода на них
#* нет, тестом их не пройти, а строк в файле всего 2-6. Реализации (.cpp) проверяются
set(LAB2_COVERAGE_EXEMPT
    src/lib/catalog/Drug.cppm
    src/lib/clients/Client.cppm
    src/lib/delivery/Vehicle.cppm
    src/lib/sales/Discount.cppm
    src/lib/staff/Employee.cppm
)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    set(LAB2_COVERAGE_INSTR "gcovr")
    #* -fprofile-abs-path пишет в .gcno абсолютные пути. Без него там лежат
    #* пути от каталога компиляции, и gcovr не находит по ним исходники
    set(LAB2_COVERAGE_FLAGS --coverage -fprofile-abs-path)

    #* Фильтры относительные, gcovr считает их от текущего каталога процесса
    #* (его задаёт WORKING_DIRECTORY цели). Абсолютные не годятся: путь уходит
    #* в регулярку без экранирования, и «+» или «(» в нём дают пустой отчёт
    set(LAB2_GCOVR_ARGS
        "-f" "src/"
        #* Из такого деструктора компилятор делает две функции: обычную и для delete через
        #* указатель на базу. У абстрактного класса вторую не вызвать никогда, и gcov
        #* считает строку непройденной, хотя своего кода в ней нет
        "--exclude-lines-by-pattern" "\\s*virtual ~\\w+\\(\\) = default;"
        #* Ограничивает обход дерева до запуска gcov
        "--exclude-directories" ".*_deps.*"
        #* Путь идёт только после --json-summary: у --json-summary-pretty
        #* аргумента нет, и путь после него gcovr прочитал бы как каталог поиска
        "--json-summary" ${LAB2_COVERAGE_JSON}
        "--json-summary-pretty"
        #* С любым другим отчётом текстовый сам не печатается
        "--txt"
    )

    set(LAB2_COVERAGE_COMMAND
        #* Каталог под сводку gcovr сам не создаёт
        COMMAND ${CMAKE_COMMAND} -E make_directory ${LAB2_COVERAGE_DIR}
        COMMAND gcovr -r ${PROJECT_SOURCE_DIR} ${LAB2_GCOVR_ARGS}
    )

    #* .gcda лежат рядом с объектниками, одной директории для них нет
    set(LAB2_COVERAGE_CLEAN_COMMAND find ${PROJECT_BINARY_DIR} -name "*.gcda" -delete)

elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
    set(LAB2_COVERAGE_INSTR "llvm")
    set(LAB2_COVERAGE_FLAGS -fprofile-instr-generate -fcoverage-mapping)

    set(LAB2_PROFRAW_DIR   ${LAB2_COVERAGE_DIR}/raw)
    set(LAB2_PROFDATA_FILE ${LAB2_COVERAGE_DIR}/report.profdata)

    #* Общие аргументы report и export. Карта покрытия лежит в бинарниках,
    #* поэтому каждый нужен отдельным -object. Пути в конце ограничивают
    #* отчёт нашими исходниками
    set(LAB2_LLVM_ARGS
        $<TARGET_FILE:unit_tests>
        -object $<TARGET_FILE:main>
        -instr-profile=${LAB2_PROFDATA_FILE}
        ${PROJECT_SOURCE_DIR}/src
    )

    #* Вложенных списков в CMake нет: обычные «;» внутри -DCMD разрезали бы
    #* его на отдельные аргументы. $<SEMICOLON> становится «;» при генерации,
    #* когда аргументы уже разделены
    list(JOIN LAB2_LLVM_ARGS "$<SEMICOLON>" llvm_args)

    #* merge переводит .profraw в .profdata, сырые llvm-cov не читает.
    #* У export нет опции файла, только stdout, отсюда RunCmd.cmake
    set(LAB2_COVERAGE_COMMAND
        COMMAND llvm-profdata merge ${LAB2_PROFRAW_DIR} -o ${LAB2_PROFDATA_FILE}
        COMMAND llvm-cov report ${LAB2_LLVM_ARGS}
        COMMAND ${CMAKE_COMMAND}
        -DOUT=${LAB2_COVERAGE_JSON}
        "-DCMD=llvm-cov$<SEMICOLON>export$<SEMICOLON>-summary-only$<SEMICOLON>${llvm_args}"
        -P ${PROJECT_SOURCE_DIR}/cmake/RunCmd.cmake
    )

    set(LAB2_COVERAGE_CLEAN_COMMAND ${CMAKE_COMMAND} -E rm -rf ${LAB2_PROFRAW_DIR})

    #* %p подставляет pid: каждый тест-кейс идёт отдельным процессом,
    #* и без шаблона следующий перезаписал бы файл предыдущего
    set(LAB2_COVERAGE_TEST_ENV "LLVM_PROFILE_FILE=${LAB2_PROFRAW_DIR}/cov-%p.profraw")
else()
    set(LAB2_COVERAGE_SUPPORTED FALSE)
    message(WARNING "Покрытие не поддержано для ${CMAKE_CXX_COMPILER_ID}")

endif()

#* На цель, а не глобальным флагом конфигурации: чужой код инструментировать
#* не нужно, а под clang в профиль попадает main из gtest
function(lab2_enable_coverage target)
    target_compile_options(${target} PUBLIC $<$<CONFIG:Coverage>:${LAB2_COVERAGE_FLAGS}>)
    target_link_options(${target} PUBLIC $<$<CONFIG:Coverage>:${LAB2_COVERAGE_FLAGS}>)
endfunction()

#* Аргументы - цели, чьи бинарники нужны отчёту
function(lab2_add_coverage_report)
    #* Цель создаётся и без поддержки, иначе пресет coverage-report упал бы
    #* на «unknown target» вместо понятной причины
    if(NOT LAB2_COVERAGE_SUPPORTED)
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
        ${LAB2_COVERAGE_COMMAND}
        COMMAND ${CMAKE_COMMAND}
        -DMIN=${LAB2_COVERAGE_MIN}
        -DJSON=${LAB2_COVERAGE_JSON}
        -DFORMAT=${LAB2_COVERAGE_INSTR}
        "-DEXEMPT=${LAB2_COVERAGE_EXEMPT}"
        -DSOURCE_DIR=${PROJECT_SOURCE_DIR}
        -P ${PROJECT_SOURCE_DIR}/cmake/CoverageCheck.cmake
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        VERBATIM
    )

    add_dependencies(coverage-report ${ARGN})
endfunction()
