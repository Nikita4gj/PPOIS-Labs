include_guard(GLOBAL)

find_program(LAB2_DOXYGEN doxygen)

#* Цель создаётся и без Doxygen, иначе пресет docs упал бы на «unknown target»
#* вместо понятной причины
if(LAB2_DOXYGEN)
    add_custom_target(docs
        COMMAND ${LAB2_DOXYGEN} docs/Doxyfile
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        COMMENT "Документация: build/docs/html/index.html"
        VERBATIM
    )
else()
    add_custom_target(docs
        COMMAND ${CMAKE_COMMAND} -E echo "Не найден doxygen: sudo dnf install doxygen"
        COMMAND ${CMAKE_COMMAND} -E false
    )
endif()
