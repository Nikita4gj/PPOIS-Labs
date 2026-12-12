include_guard(GLOBAL)

#* Предупреждения по умолчанию считаются ошибками. -Wfloat-equal не включён:
#* точное сравнение double здесь решение, а не ошибка, см. docs/adr/0002
option(LAB1_WARNINGS_AS_ERRORS "Предупреждения как ошибки" ON)

function(lab1_add_warnings target) #* ставит набор предупреждений на цель
    target_compile_options(${target} PUBLIC
        -Wall -Wextra
        -Wimplicit-fallthrough
        -Wpedantic -Wconversion
        -Wold-style-cast -Wshadow
        -Wcast-align
        -Wdouble-promotion -Wcast-qual
        -Woverloaded-virtual -Wformat=2
        -Wzero-as-null-pointer-constant
        -Wnon-virtual-dtor -Wnull-dereference
        -Wsuggest-override -Wmisleading-indentation
        #* Генераторное выражение: эти флаги знает только GCC, у clang их нет
        $<$<CXX_COMPILER_ID:GNU>:-Wnoexcept -Wuseless-cast -Wduplicated-cond -Wlogical-op>
        #* Для BMI модулей CMake зовёт clang с --precompile и лишним -c,
        #* под -Werror это предупреждение останавливает сборку
        $<$<CXX_COMPILER_ID:Clang,AppleClang>:-Wno-unused-command-line-argument>)

    if(LAB1_WARNINGS_AS_ERRORS)
        target_compile_options(${target} PUBLIC -Werror)
    endif()
endfunction()
