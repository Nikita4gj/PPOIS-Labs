add_executable(main main.cpp)

#* Модули меню нужны только самой программе, поэтому набор закрытый: PRIVATE, а не PUBLIC
target_sources(main
    PRIVATE
        FILE_SET CXX_MODULES
        FILES
            Console.cppm
            menus.cppm
    PRIVATE
        Console.cpp
        vector_menu.cpp
        polynomial_menu.cpp
)

target_link_libraries(main PRIVATE lab1::domain)
