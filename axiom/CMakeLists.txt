set(AXM_SRCS
        ${CMAKE_CURRENT_SOURCE_DIR}/src/AssetManager.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Assets.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Camera.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Defaults.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/ECS.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Engine.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/ImGuiUtils.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Input.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Mesh.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/MeshECS.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/TransformECS.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Model.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Pipeline.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Profile.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Renderer.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Shader.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Shapes.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/STL.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Texture.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/TextureAsset.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Transform.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Utils.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Viewport.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Window.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/GPU.cpp
)
## Add Axiom logging impl. to VKU
target_sources(vku PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/VkuLogging.cpp)

add_library(axiom STATIC
        ${THIRD_PARTY_DIRS}/imguizmo/ImGuizmo.cpp
        ${AXM_SRCS}
)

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
        ${CMAKE_CURRENT_SOURCE_DIR}/include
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
