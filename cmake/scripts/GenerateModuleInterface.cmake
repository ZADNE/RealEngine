# author    Dubsky Tomas

include("${CMAKE_CURRENT_LIST_DIR}/Utility.cmake")

function(_re_generate_module_interface target)
    get_target_property(module_dir ${target} RE_MODULE_DIR)
    if(NOT module_dir)
        return() # Target does not use generated module interfaces
    endif()

    # Get path to module base in source and binary directories
    get_target_property(source_dir_abs ${target} RE_BASE_DIR_ABS)
    set(source_module_base_dir "${source_dir_abs}/${module_dir}")
    get_target_property(bin_dir ${target} BINARY_DIR)
    get_target_property(base_dir_rel ${target} RE_BASE_DIR_REL)
    set(bin_module_base_dir "${bin_dir}/${base_dir_rel}/${module_dir}")

    # Add interface modules
    get_target_property(itf_modules ${target} RE_INTERFACE_MODULE_EXPORT_IMPORTS)
    list(APPEND exports_imports ${itf_modules})

    # Add submodule targets
    get_target_property(itf_libs ${target} INTERFACE_LINK_LIBRARIES)
    foreach(itf_lib IN LISTS itf_libs)
        if(NOT TARGET ${itf_lib})
            continue()
        endif()
        get_target_property(is_lib_real ${itf_lib} RE_IS_REAL_TARGET)
        get_target_property(lib_bin_dir ${itf_lib} BINARY_DIR)
        get_target_property(lib_base_dir_rel ${itf_lib} RE_BASE_DIR_REL)
        get_target_property(lib_module_dir ${itf_lib} RE_MODULE_DIR)
        set(lib_bin_module_base_dir
            "${lib_bin_dir}/${lib_base_dir_rel}/${lib_module_dir}"
        )
        cmake_path(IS_PREFIX
            bin_module_base_dir
            ${lib_bin_module_base_dir}
            is_submodule
        )
        if(NOT is_lib_real OR NOT is_submodule)
            continue()
        endif()
        _re_dir_to_module_name(${lib_module_dir} lib_module_name)
        list(APPEND exports_imports ${lib_module_name})
    endforeach()

    # Add module partitions
    get_property(module_part_paths
        FILE_SET re_public_module_interfaces
        TARGET ${target}
        PROPERTY SOURCES
    )
    foreach(module_part_path IN LISTS module_part_paths)
        if(source_module_base_dir PATH_IS_PREFIX module_part_path)
            set(module_base_dir ${source_module_base_dir})
        elseif(bin_module_base_dir PATH_IS_PREFIX module_part_path)
            set(module_base_dir ${bin_module_base_dir})
        else()
            message(FATAL_ERROR "File '${module_part_path}' is not inside source or binary directory. "
                                "Source: '${source_module_base_dir}', binary: '${bin_module_base_dir}'.")
        endif()
        cmake_path(
            RELATIVE_PATH module_part_path
            BASE_DIRECTORY ${module_base_dir}
        )
        cmake_path(REMOVE_EXTENSION module_part_path LAST_ONLY)
        string(REPLACE "." "_" module_part_path ${module_part_path})
        string(REPLACE "/" "." module_part_path ${module_part_path})
        list(APPEND exports_imports ":${module_part_path}")
    endforeach()

    # Configure the file
    _re_dir_to_module_name(${module_dir} module_name)
    get_target_property(target_bin_dir ${target} BINARY_DIR)
    get_target_property(base_dir_rel ${target} RE_BASE_DIR_REL)
    set(interface_module "${target_bin_dir}/${base_dir_rel}/${module_dir}/${target}.cppm")
    _re_generate_configured_file(
        "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../cpp_templates/ModuleInterface.cppm.in"
        ${interface_module}
    )

    # Make the file part of target
    target_sources(${target}
        PUBLIC
            FILE_SET re_public_module_interfaces
            FILES ${interface_module}
    )
endfunction()