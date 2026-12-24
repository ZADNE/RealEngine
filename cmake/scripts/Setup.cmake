# author     Dubsky Tomas
include_guard()


if (GENERATOR_IS_MULTI_CONFIG)
    message(FATAL_ERROR "Real: using ${CMAKE_GENERATOR} which is multi-config generator. "
                        "Multi-config generators are not supported by RealEngine. "
                        "Use -G CMake CLI option to select a different generator.")
endif()

function(_re_define_target_property_and_cache_var NAME)
    set(options "")
    set(one_value_keywords "TYPE")
    set(multi_value_keywords "HELP;VALUE")
    cmake_parse_arguments(PARSE_ARGN "ARG"
        "${options}" "${one_value_keywords}" "${multi_value_keywords}"
    )
    set(CACHE{${NAME}}
        TYPE ${ARG_TYPE}
        HELP ${ARG_HELP}
        VALUE ${ARG_VALUE}
    )
    define_property(TARGET
        PROPERTY ${NAME}
        BRIEF_DOCS ${ARG_HELP}
        INITIALIZE_FROM_VARIABLE ${NAME}
    )
endfunction()

# File extension interpretation
_re_define_target_property_and_cache_var(
    RE_MODULE_INTERFACE_EXTENSIONS
    TYPE  STRING
    HELP  "Extensions interpreted as C++ interface or partition module units"
    VALUE ".cppm"
)
_re_define_target_property_and_cache_var(
    RE_HEADER_EXTENSIONS
    TYPE  STRING
    HELP  "Extensions interpreted as C++ header files"
    VALUE ".hpp;.h"
)
_re_define_target_property_and_cache_var(
    RE_SOURCE_EXTENSIONS
    TYPE  STRING
    HELP  "Extensions interpreted as C++ source files"
    VALUE ".cpp;.c"
)
_re_define_target_property_and_cache_var(
    RE_GLSL_HEADER_EXTENSIONS
    TYPE  STRING
    HELP  "Extensions interpreted as GLSL header files"
    VALUE ".glsl"
)
_re_define_target_property_and_cache_var(
    RE_GLSL_STAGE_EXTENSIONS
    TYPE  STRING
    HELP  "Extensions interpreted as GLSL stage files"
    VALUE ".vert;.tesc;.tese;.geom;.frag;.comp"
)

# Other custom properties with cache initialization
_re_define_target_property_and_cache_var(
    RE_MODULE_DIR
    TYPE  STRING
    HELP  "Path to directory that is root of the module that the project implements. "
          "The module's name is derived from this. Do not include leading or trailing slash."
    VALUE ""
)
_re_define_target_property_and_cache_var(
    RE_INTERFACE_MODULE_EXPORT_IMPORTS
    TYPE  STRING
    HELP  "Semicolon-separated list of modules that will be exported in the generated "
          "module interface. Used only if RE_MODULE_DIR is set."
    VALUE ""
)
_re_define_target_property_and_cache_var(
    RE_SOURCES_AS_IMPL_UNITS
    TYPE  BOOL
    HELP  "Tells whether all source files are interpreted as module implementation units"
    VALUE ON
)
_re_define_target_property_and_cache_var(
    RE_GLSL_STANDARD
    TYPE  STRING
    HELP  "The standard used to compile GLSL shaders"
    VALUE "460"
)
_re_define_target_property_and_cache_var(
    RE_SHADER_NAMESPACE
    TYPE  STRING
    HELP  "C++ wrapper code for shaders (headers and sources) will be put into this namespace."
    VALUE ""
)

set(CACHE{RE_REAL_TARGET_DEFAULT_PROPERTY_OVERRIDES}
    TYPE STRING
    HELP "Property name-value pairs that are set for real targets when they're created."
    VALUE 
        CXX_STANDARD                    23
        CXX_MODULE_STD                  ON
        INTERPROCEDURAL_OPTIMIZATION    $<NOT:$<CONFIG:Debug>>
        COMPILE_WARNING_AS_ERROR        $<IF:$<CXX_COMPILER_ID:Clang>,NO,YES>
        VS_JUST_MY_CODE_DEBUGGING       $<CONFIG:Debug>
        MSVC_DEBUG_INFORMATION_FORMAT   $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:MSVC>>:EditAndContinue>
)
