# author     Dubsky Tomas

include("${CMAKE_CURRENT_LIST_DIR}/Setup.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/SourceProcessing.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/FinalizeTarget.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/ResourcePackaging.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/GenerateClangToolConfigFiles.cmake")

# Do not use directly, use re_add_library or re_add_executable
macro(_re_add_real_target target)
    get_target_property(source_dir ${target} SOURCE_DIR)
    set_target_properties(${target} PROPERTIES
        RE_BASE_DIR_REL             "."
        RE_BASE_DIR_ABS             "${source_dir}"
        RE_SETUP_FILEPATH_REL       ""
        RE_SETUP_MODULE             ""
        RE_GLSL_HEADERS_REL         ""
        RE_GLSL_SOURCES_REL         ""
        RE_IS_REAL_TARGET           YES
        ${RE_REAL_TARGET_DEFAULT_PROPERTY_OVERRIDES}
    )
    cmake_language(DEFER CALL _re_finalize_real_target ${target})
endmacro()

# Adds a Real library
# Add both C++ and GLSL sources via re_target_sources
macro(re_add_library)
    add_library(${ARGV})
    _re_add_real_target(${ARGV0})
endmacro()

# Adds a Real library
# Add both C++ and GLSL sources via re_target_sources
macro(re_add_executable)
    add_executable(${ARGV})
    _re_add_real_target(${ARGV0})
    # Copy DLLs in post build step
    add_custom_command(TARGET ${ARGV0} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E
            copy -t "$<TARGET_FILE_DIR:${ARGV0}>" "$<TARGET_RUNTIME_DLLS:${ARGV0}>"
        COMMAND_EXPAND_LISTS
    )
endmacro()
