# author    Dubsky Tomas

cmake_minimum_required(VERSION 4.5)
project(RealEngine)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
include(FetchContent)

set(CACHE{RE_BUILDING_ENGINE_FROM_SOURCE}
    TYPE INTERNAL
    HELP "Whether building RealEngine from source (as opposed to using installed)"
    VALUE TRUE
)

include("cmake/scripts/RealEngine.cmake")
include("cmake/scripts/GetRealEngineVersion.cmake")
include("cmake/scripts/GenerateClangToolConfigFiles.cmake")

re_generate_clang_tool_config_files(
    CLANG-TIDY_HEADER_FILTER_REGEX "RealEngine/(src|tools)/*.hpp$"
)

function(_re_FetchContent_MakeAvailable)
    set(CMAKE_EXPORT_COMPILE_COMMANDS OFF)
    set(CMAKE_CXX_CLANG_TIDY "")
    FetchContent_MakeAvailable(${ARGV})
endfunction()


# Find/fetch dependencies
block(PROPAGATE bit7z_aliased_target runtime_bundled_artifacts)
    # Git (required to download some dependencies)
    find_package(Git REQUIRED)

    # Vulkan 1.4 SDK
    find_package(Vulkan 1.4.363 REQUIRED COMPONENTS glslc)
    # Vulkan as C++ module
    if(NOT TARGET Vulkan::HppModule)
        add_library(Vulkan-HppModule OBJECT)
        add_library(Vulkan::HppModule ALIAS Vulkan-HppModule)
        target_sources(Vulkan-HppModule PUBLIC
            FILE_SET CXX_MODULES
            BASE_DIRS ${Vulkan_INCLUDE_DIR}
            FILES
                "${Vulkan_INCLUDE_DIR}/vulkan/vulkan.cppm"
                "${Vulkan_INCLUDE_DIR}/vulkan/vulkan_video.cppm"
        )
        set_target_properties(Vulkan-HppModule PROPERTIES
            CXX_STANDARD            23
            CXX_MODULE_STD          ON
            EXPORT_COMPILE_COMMANDS OFF
        )
        target_include_directories(Vulkan-HppModule PUBLIC ${Vulkan_INCLUDE_DIR})
    endif()

    # SDL3
    find_package(SDL3 CONFIG REQUIRED GLOBAL COMPONENTS SDL3-shared)
    find_package(SDL3_ttf CONFIG REQUIRED GLOBAL COMPONENTS SDL3_ttf-shared)
    list(APPEND runtime_bundled_artifacts SDL3::SDL3-shared SDL3_ttf::SDL3_ttf-shared)

    # SPIRV-Cross
    FetchContent_Declare(SPIRV-Cross
        URL https://github.com/KhronosGroup/SPIRV-Cross/archive/refs/tags/vulkan-sdk-1.4.363.0.tar.gz
    )

    # OpenGL Mathematics (GLM)
    set(GLM_BUILD_INSTALL ON CACHE INTERNAL "")
    set(GLM_BUILD_LIBRARY OFF CACHE INTERNAL "")
    FetchContent_Declare(glm
        URL https://github.com/g-truc/glm/archive/refs/tags/1.0.1.tar.gz
    )

    # bit7z
    set(BIT7Z_7ZIP_VERSION "23.01" CACHE INTERNAL "")
    FetchContent_Declare(bit7z
        URL https://github.com/rikyoz/bit7z/archive/refs/tags/v4.0.11.zip
    )

    # nlohmann json
    set(JSON_Install ON CACHE INTERNAL "")
    set(NLOHMANN_JSON_BUILD_MODULES ON CACHE INTERNAL "")
    FetchContent_Declare(json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG 8b44d8c2e39f88a6e8172dd5f2ae5e298c1f16a5
    )

    # Make all imported libs implicitly install as a part of RealEngine_Development
    set(CMAKE_INSTALL_DEFAULT_COMPONENT_NAME RealEngine_Development)

    # Download remote libs
    _re_FetchContent_MakeAvailable(SPIRV-Cross glm bit7z json)

    # GLM as C++20 module
    if(NOT TARGET glm::glm-cpp-module)
        get_target_property(glm_include_dirs glm::glm-header-only INTERFACE_INCLUDE_DIRECTORIES)
        list(GET glm_include_dirs 0 glm_include_dir)
        add_library(glm-glm-cpp-module OBJECT)
        target_sources(glm-glm-cpp-module PUBLIC
            FILE_SET CXX_MODULES
            BASE_DIRS ${glm_include_dir}
            FILES
                "${glm_include_dir}/glm/glm.cppm"
        )
        set_target_properties(glm-glm-cpp-module
            PROPERTIES
                CXX_STANDARD                23
        )
        target_include_directories(glm-glm-cpp-module PUBLIC ${glm_include_dir})
        target_compile_definitions(glm-glm-cpp-module
            PUBLIC
                "GLM_FORCE_SWIZZLE"
                "GLM_GTC_INLINE_NAMESPACE"
                "GLM_EXT_INLINE_NAMESPACE"
                "GLM_GTX_INLINE_NAMESPACE"
        )
        add_library(glm::glm-cpp-module ALIAS glm-glm-cpp-module)
    endif()

    # Create imported targets for dlls
    if(WIN32)
        function(_re_declare_dll target path)
            add_library(${target} SHARED IMPORTED GLOBAL)
            set_target_properties(${target} PROPERTIES
                IMPORTED_LOCATION ${path}
            )
            list(APPEND runtime_bundled_artifacts ${target})
            set(runtime_bundled_artifacts "${runtime_bundled_artifacts}" PARENT_SCOPE)
        endfunction()

        _re_declare_dll(7z_dll "${CMAKE_CURRENT_SOURCE_DIR}/external/bin/win_x64/7z.dll")
    endif()

    # Remove interface headers with absolute paths from bit7z target
    get_target_property(bit7z_aliased_target bit7z ALIASED_TARGET)
    if(NOT TARGET ${bit7z_aliased_target})
        set(bit7z_aliased_target bit7z)
    endif()
    set_target_properties(${bit7z_aliased_target}
        PROPERTIES
            INTERFACE_SOURCES ""
    )

    # Add embedded libs
    add_subdirectory(external)
endblock()

# RealEngine libraries
block(PROPAGATE RealEngine_sublibs)
    # RealEngine is composed of a number of static sub-libraries
    # This function sets common properties
    function(_re_add_realengine_sublib target_name module_dir)
        re_add_library(${target_name} STATIC)
        re_target_init_file_sets(${target_name}
            BASE_DIR "src"
        )
        set_target_properties(${target_name} PROPERTIES
            RE_SHADER_NAMESPACE "re::glsl"
            RE_MODULE_DIR ${module_dir}
            RE_INTERFACE_MODULE_EXPORT_IMPORTS
                "std;vulkan;vk_mem_alloc;glm;nlohmann.json"
        )
        target_include_directories(${target_name}
            PUBLIC
                "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>"
                "$<INSTALL_INTERFACE:.>"
        )
        target_link_libraries(${target_name}
            PUBLIC
                Vulkan::HppModule
                vma
                SDL3::SDL3
                glm::glm-cpp-module
                bit7z
                nlohmann_json_modules
                ImGui
                lodepng
            PRIVATE
                ${CMAKE_DL_LIBS}
                SDL3_ttf::SDL3_ttf
                spirv-cross-core
                spirv-cross-reflect
                filewatch
        )
        target_compile_definitions(${target_name}
            PUBLIC
                "RE_BUILDING_FOR_DEBUG=$<CONFIG:Debug>"
                "RE_BUILDING_FOR_RELEASE=$<CONFIG:Release>"

                "RE_BUILDING_FOR_WINDOWS=$<PLATFORM_ID:Windows>"
                "RE_BUILDING_FOR_LINUX=$<PLATFORM_ID:Linux>"
        )
        list(APPEND RealEngine_sublibs ${target_name})
        set(RealEngine_sublibs "${RealEngine_sublibs}" PARENT_SCOPE)
    endfunction()

    # RealEngine sublibs
    _re_add_realengine_sublib(RealEngine_utility "realengine/utility")
    _re_add_realengine_sublib(RealEngine         "realengine")
    target_link_libraries(RealEngine PUBLIC RealEngine_utility)
    add_subdirectory("src")
endblock()

# Miscelaneous/supplementary target
block(PROPAGATE RTICreator)
    # Doxygen documentation
    find_package(Doxygen)
    if (Doxygen_FOUND)
        re_get_engine_version(realengine_version)
        set(doxyfile_template "${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile")
        set(doxyfile "${CMAKE_CURRENT_BINARY_DIR}/Doxyfile")
        configure_file(
            "${doxyfile_template}"
            "${doxyfile}"
            @ONLY
        )

        add_custom_target(RealEngine_Documentation
            ALL
            COMMAND "${DOXYGEN_EXECUTABLE}" "${doxyfile}"
            WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
            VERBATIM
        )
    endif()

    # ResourcePackager
    re_add_executable(ResourcePackager)
    re_target_init_file_sets(ResourcePackager
        BASE_DIR "tools"
    )
    target_link_libraries(ResourcePackager
        PRIVATE
            argparse
            bit7z
            RealEngine_utility
    )
    re_copy_7z_dll_to_target(ResourcePackager)

    # RTICreator (Windows only)
    if (WIN32)
        re_add_executable(RTICreator)
        re_target_init_file_sets(RTICreator
            BASE_DIR "tools"
        )
        target_link_libraries(RTICreator PRIVATE RealEngine)
        set(RTICreator "RTICreator")
    else()
        set(RTICreator "")
    endif()
    add_subdirectory("tools")
endblock()

# Installation
block()
    # The main install command
    install(
        TARGETS
            Vulkan-HppModule vma glm::glm-cpp-module ${bit7z_aliased_target}
            nlohmann_json_modules ImGui lodepng argparse filewatch
            ${RealEngine_sublibs}
            ResourcePackager ${RTICreator}
        EXPORT                  RealEngineTargets
        RUNTIME # Tool executables are part of RealEngine development
            DESTINATION         "${CMAKE_INSTALL_BINDIR}"
            COMPONENT           RealEngine_Development
        LIBRARY
            DESTINATION         "${CMAKE_INSTALL_LIBDIR}"
            COMPONENT           RealEngine_Development
            NAMELINK_COMPONENT  RealEngine_Development
        ARCHIVE
            DESTINATION         "${CMAKE_INSTALL_LIBDIR}"
            COMPONENT           RealEngine_Development
        FILE_SET re_public_headers
            DESTINATION         "${CMAKE_INSTALL_INCLUDEDIR}"
            COMPONENT           RealEngine_Development
        FILE_SET HEADERS
            DESTINATION         "${CMAKE_INSTALL_INCLUDEDIR}"
            COMPONENT           RealEngine_Development
        FILE_SET re_public_module_interfaces
            DESTINATION         "${CMAKE_INSTALL_INCLUDEDIR}"
            COMPONENT           RealEngine_Development
        FILE_SET CXX_MODULES
            DESTINATION         "${CMAKE_INSTALL_INCLUDEDIR}"
            COMPONENT           RealEngine_Development
        CXX_MODULES_BMI
            DESTINATION         "${CMAKE_INSTALL_INCLUDEDIR}"
            COMPONENT           RealEngine_Development
    )

    # Manually install RealShaders because it contains GLSL that normally is not installed
    install(
        DIRECTORY   "${CMAKE_CURRENT_SOURCE_DIR}/src/realshaders"
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
        COMPONENT   RealEngine_Development
    )

    # Manually install headers and necessary scripts for bit7z
    # because it does not have install rules
    install(
        DIRECTORY   "${FETCHCONTENT_BASE_DIR}/bit7z-src/include/bit7z"
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
        COMPONENT   RealEngine_Development
    )
    install(
        FILES
            "${FETCHCONTENT_BASE_DIR}/bit7z-src/cmake/FilesystemDetect.cmake"
            "${FETCHCONTENT_BASE_DIR}/bit7z-src/cmake/BuildOptions.cmake"
            "${FETCHCONTENT_BASE_DIR}/bit7z-src/cmake/Dependencies.cmake"
        DESTINATION "${CMAKE_INSTALL_DATAROOTDIR}/bit7z/cmake"
        COMPONENT   RealEngine_Development
    )

    # Install bundled precompiled dlls of external projects
    install(
        IMPORTED_RUNTIME_ARTIFACTS ${runtime_bundled_artifacts} # SDL DLLs are not bundled
        RUNTIME
            DESTINATION "${CMAKE_INSTALL_BINDIR}"
            COMPONENT   RealEngine_Development
    )
    set(CACHE{RE_RUNTIME_ARTIFACTS}
        TYPE INTERNAL
        HELP "Downstream projects should install these runtime artifacts from these targets"
        VALUE ${runtime_bundled_artifacts}
    )

    # Install documentation
    install(
        DIRECTORY   "${CMAKE_CURRENT_BINARY_DIR}/doc/"
        DESTINATION "${CMAKE_INSTALL_DOCDIR}"
        COMPONENT   RealEngine_Development
        OPTIONAL
    )

    # Configure/generate and install CMake scripts
    re_get_engine_version(realengine_version)
    write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/RealEngineConfigVersion.cmake"
        VERSION ${realengine_version}
        COMPATIBILITY SameMajorVersion
    )
    install(
        EXPORT RealEngineTargets
        FILE "RealEngineTargets.cmake"
        DESTINATION "${CMAKE_INSTALL_DATAROOTDIR}/RealEngine/cmake"
        COMPONENT RealEngine_Development
    )
    configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/cmake_templates/RealEngineConfig.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/RealEngineConfig.cmake"
        @ONLY
    )
    install(
        FILES
            "${CMAKE_CURRENT_BINARY_DIR}/RealEngineConfig.cmake"
            "${CMAKE_CURRENT_BINARY_DIR}/RealEngineConfigVersion.cmake"
        DESTINATION
            "${CMAKE_INSTALL_DATAROOTDIR}/RealEngine/cmake"
        COMPONENT RealEngine_Development
    )
    install( # RealEngine CMake scripts and condegen template files
        DIRECTORY
            "${CMAKE_CURRENT_SOURCE_DIR}/cmake/cpp_templates"
            "${CMAKE_CURRENT_SOURCE_DIR}/cmake/other_templates"
            "${CMAKE_CURRENT_SOURCE_DIR}/cmake/scripts"
        DESTINATION
            "${CMAKE_INSTALL_DATAROOTDIR}/RealEngine/cmake"
        COMPONENT RealEngine_Development
    )
endblock()
