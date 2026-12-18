include_guard(GLOBAL)

#* Делит свойство цели на два набора: own - повешено на саму цель,
#* inherited - приедет от наших зависимостей через их INTERFACE_<свойство>.
#* Чужие цели не обходятся.
function(get_target_options target option_name own_var inherited_var)
    get_target_property(own ${target} ${option_name})

    #* Отсутствующее свойство - это «<имя>-NOTFOUND», а не пустота:
    #* иначе это значение попало бы первым элементом списка
    if(NOT own)
        set(own "")
    endif()

    set(inherited "")
    set(worklist ${target})
    set(visited "")

    #* Цикл, а не рекурсия: на каждом уровне рекурсии результат пришлось бы
    #* передавать наверх через PARENT_SCOPE
    while(worklist)
        list(POP_FRONT worklist current)

        if(current IN_LIST visited)
            continue()
        endif()

        list(APPEND visited ${current})

        #* В зависимостях бывают не только цели: голые имена вроде pthread
        #* и выражения вида $<LINK_ONLY:...>
        if(NOT TARGET ${current})
            continue()
        endif()

        get_target_property(imported ${current} IMPORTED)
        get_target_property(dir ${current} SOURCE_DIR)
        cmake_path(IS_PREFIX PROJECT_SOURCE_DIR "${dir}" NORMALIZE inside)

        #* Признака нужно два: IMPORTED отсекает системные цели, SOURCE_DIR -
        #* подключённые снаружи, вроде gtest из FetchContent. По отдельности
        #* не работают: у импортированной цели SOURCE_DIR указывает на наш каталог
        if(imported OR NOT inside)
            continue()
        endif()

        get_target_property(libs ${current} LINK_LIBRARIES)
        #* У импортированных и интерфейсных целей зависимости лежат только
        #* в INTERFACE_LINK_LIBRARIES
        get_target_property(interface_libs ${current} INTERFACE_LINK_LIBRARIES)

        if(libs)
            list(APPEND worklist ${libs})
        endif()

        if(interface_libs)
            list(APPEND worklist ${interface_libs})
        endif()

        #* Саму цель пропускаем: PUBLIC кладёт флаги и в COMPILE_OPTIONS,
        #* и в INTERFACE_COMPILE_OPTIONS, иначе они попадут в оба набора
        if(NOT current STREQUAL target)
            get_target_property(interface_options ${current} INTERFACE_${option_name})

            if(interface_options)
                list(APPEND inherited ${interface_options})
            endif()
        endif()
    endwhile()

    if(inherited)
        list(REMOVE_DUPLICATES inherited)
    endif()

    set(${own_var} "${own}" PARENT_SCOPE)
    set(${inherited_var} "${inherited}" PARENT_SCOPE)
endfunction()
