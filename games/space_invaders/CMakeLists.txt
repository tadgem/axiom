file(GLOB_RECURSE SPACE_SRC CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)

message("Space Invaders Source : ${SPACE_SRC}")

add_axiom_example(axiom-space-invaders "${SPACE_SRC}")
target_include_directories(axiom-space-invaders PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)