cmake_minimum_required(VERSION 3.18)
project(axiom)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build static libraries" FORCE)

enable_testing()

include(cmake/AxiomUtils.cmake)

find_program(AXIOM_CLANG_FORMAT NAMES clang-format)
if (AXIOM_CLANG_FORMAT)
    add_custom_target(format
            COMMAND ${CMAKE_COMMAND}
            -DAXIOM_SOURCE_DIR=${CMAKE_SOURCE_DIR}
            -DAXIOM_FORMAT_IN_PLACE=ON
            -P ${CMAKE_SOURCE_DIR}/cmake/CheckFormat.cmake
            COMMENT "Formatting Axiom C++ sources with clang-format"
            VERBATIM)

    add_custom_target(check-format
            COMMAND ${CMAKE_COMMAND}
            -DAXIOM_SOURCE_DIR=${CMAKE_SOURCE_DIR}
            -P ${CMAKE_SOURCE_DIR}/cmake/CheckFormat.cmake
            COMMENT "Checking Axiom C++ source formatting with clang-format"
            VERBATIM)

    add_test(NAME format-check
            COMMAND ${CMAKE_COMMAND}
            -DAXIOM_SOURCE_DIR=${CMAKE_SOURCE_DIR}
            -P ${CMAKE_SOURCE_DIR}/cmake/CheckFormat.cmake)
endif ()

if (MSVC)
    add_compile_options(/Zc:preprocessor)
endif ()

message("-- Axiom : Configuring build --")

# mimalloc
set(MI_BUILD_SHARED OFF CACHE BOOL "" FORCE)
set(MI_BUILD_STATIC ON CACHE BOOL "" FORCE)
set(MI_BUILD_OBJECT OFF CACHE BOOL "" FORCE)
set(MI_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(MI_OVERRIDE OFF CACHE BOOL "" FORCE)
set(MIMALLOC_INCLUDE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/external/third_party/mimalloc/include)
add_subdirectory(external/third_party/mimalloc)

# vku (Vulkan helper library) - provides SDL3, assimp, glm, volk, imgui, nanovg,
# im3d and runtime GLSL compilation via shaderc.
set(VKU_ENABLE_SLANG OFF CACHE BOOL "" FORCE)
set(VKU_RT_SHADER_COMPILATION ON CACHE BOOL "" FORCE)
set(VKU_BUILD_EXAMPLES ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_MINIZIP ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_WARNINGS_AS_ERRORS OFF CACHE BOOL "" FORCE)
add_subdirectory(external/submodules/vku)

# ImGuiZmo (the rest of the ImGui stack comes from vku).
add_subdirectory(external/third_party/imguizmo)

# Flecs
set(FLECS_SHARED OFF CACHE BOOL "" FORCE)
set(FLECS_STATIC ON CACHE BOOL "" FORCE)
add_subdirectory(external/submodules/flecs)

# Jolt
set(JPH_USE_DX12 OFF CACHE BOOL "" FORCE)
set(JPH_BUILD_SHARED_LIBS OFF CACHE BOOL "Disable Jolt shared libs" FORCE)
set(OVERRIDE_CXX_FLAGS OFF CACHE BOOL "Disable Jolt overriding CXX flags" FORCE)
set(USE_STATIC_MSVC_RUNTIME_LIBRARY OFF CACHE BOOL "Disable Jolt static MSVC runtime library" FORCE)
add_subdirectory(external/submodules/jolt/Build)

# VFSPP
add_subdirectory(external/submodules/vfspp)
# vfspp propagates warning suppressions intended for its bundled miniz-cpp copy.
# Its headers are treated as system headers below, so do not leak those flags
# into Axiom targets.
set_property(TARGET vfspp PROPERTY INTERFACE_COMPILE_OPTIONS "")

# Third Party Dirs
set(SUBMODULE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/external/submodules)
set(THIRD_PARTY_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/external/third_party)
set(SINGLE_HEADER_INCLUDE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/external/third_party/single_headers)

# Treat third-party dependency headers as system headers so warnings from
# vendored code do not enter the Axiom warning baseline.
foreach (_axiom_third_party_target IN ITEMS
        Jolt
        vfspp
        flecs_static
        mimalloc-static
        assimp
        SDL3-static
        volk
        Vulkan-Headers
        glm
        shaderc
        shaderc_util)
    axiom_mark_interface_includes_system(${_axiom_third_party_target})
endforeach ()

# AXIOM
set(AXIOM_RESOURCES_DIR ${CMAKE_CURRENT_SOURCE_DIR}/resources)
add_subdirectory(axiom)

# TODO : Allow tests and examples to be defined in subdirectories
# issue with required DLLs not being copied to correct directory

option(AXIOM_BUILD_TESTS "Build Axiom tests" ${PROJECT_IS_TOP_LEVEL})
option(AXIOM_BUILD_EXAMPLES "Build Axiom examples" ${PROJECT_IS_TOP_LEVEL})
option(AXIOM_BUILD_DOODLES "Build Axiom Doodles" ${PROJECT_IS_TOP_LEVEL})

if (AXIOM_BUILD_TESTS)
    add_subdirectory(tests)
endif ()

if (AXIOM_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif ()

if (AXIOM_BUILD_DOODLES)
    add_subdirectory(meta/doodles)
endif ()


add_subdirectory(games/space_invaders)

