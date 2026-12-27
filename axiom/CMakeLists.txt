file(GLOB_RECURSE AXM_SRCS CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)

add_library(axiom STATIC
        ${THIRD_PARTY_DIRS}/imguizmo/ImGuizmo.cpp
        ${AXM_SRCS}
)

set_warnings_as_errors(axiom)
suppress_warnings_as_errors_sources(${THIRD_PARTY_DIRS}/imguizmo/ImGuizmo.cpp)

target_link_libraries(axiom PUBLIC
        vku
        vku-sdl
        SDL3-static
        assimp
        flecs_static
        mimalloc-static
        Jolt
        vfspp
)

set(AXIOM_INCLUDES
        ${CMAKE_CURRENT_SOURCE_DIR}/include)

set(AXIOM_THIRD_PARTY_INCLUDES
        ${IMGUIZMO_INCLUDE_DIRS}
        ${SDL_INCLUDES}
        ${ASSIMP_INCLUDES}
        ${GLM_INCLUDES}
        ${MIMALLOC_INCLUDE_DIRS}
        ${SINGLE_HEADER_INCLUDE_DIRS}
        ${SUBMODULE_DIRS}/flecs/include
        ${SUBMODULE_DIRS}/vfspp/include)

target_include_directories(axiom PUBLIC
        ${AXIOM_INCLUDES}
)

target_include_directories(axiom SYSTEM PUBLIC
        ${AXIOM_THIRD_PARTY_INCLUDES}
)

# Enable multithreading support for vfspp
target_compile_definitions(axiom PUBLIC VFSPP_MT_SUPPORT_ENABLED)

# Compiler Specific Config
# for some reason stacktrace is not linked as a standard library...
if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    if (CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL 14)
        target_link_libraries(axiom PUBLIC stdc++exp)
    else ()
        target_link_libraries(axiom PUBLIC stdc++_libbacktrace)
    endif ()
endif ()


if (MSVC)
    target_compile_options(axiom PUBLIC /bigobj)
endif ()
