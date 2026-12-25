add_executable(main main.cpp)

#* Меню входит прямо в программу, а не в отдельную библиотеку: на цепочке
#* из двух библиотек с модулями clang 22 и CMake 4.3 падают
target_sources(main
    PRIVATE
        FILE_SET CXX_MODULES
        FILES
            ConsoleReader.cppm
            demo_data.cppm
            Menu.cppm
    PRIVATE
        ConsoleReader.cpp
        demo_data.cpp
        Menu.cpp
)

target_link_libraries(main PRIVATE lab2::domain)
