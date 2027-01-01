# author    Dubsky Tomas

include("${CMAKE_CURRENT_LIST_DIR}/Utility.cmake")

function(re_generate_clang_tool_config_files)
    set(one_value_args
        CLANG-FORMAT_PROJECT_INCLUDE_REGEX
        CLANG-TIDY_HEADER_FILTER_REGEX
    )
    set(multi_value_args "")
    cmake_parse_arguments(ARG "" "${one_value_args}" "${multi_value_args}" ${ARGN})

    if(NOT DEFINED ARG_CLANG-FORMAT_PROJECT_INCLUDE_REGEX)
        set(ARG_CLANG-FORMAT_PROJECT_INCLUDE_REGEX "^<>$")
    endif()
    configure_file(
        "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../other_templates/.clang-format.in"
        "${CMAKE_CURRENT_SOURCE_DIR}/.clang-format"
        @ONLY
    )

    if(NOT DEFINED ARG_CLANG-TIDY_HEADER_FILTER_REGEX)
        set(ARG_CLANG-TIDY_HEADER_FILTER_REGEX ".*")
    endif()
    configure_file(
        "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../other_templates/.clang-tidy.in"
        "${CMAKE_CURRENT_SOURCE_DIR}/.clang-tidy"
        @ONLY
    )
    configure_file(
        "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../other_templates/.clang-tidy.in"
        "${CMAKE_CURRENT_BINARY_DIR}/.clang-tidy"
        @ONLY
    )
endfunction()
