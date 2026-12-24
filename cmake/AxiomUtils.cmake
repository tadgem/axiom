function(set_warnings_as_errors name)
    set_property(TARGET ${name} PROPERTY COMPILE_WARNING_AS_ERROR ON)
    if (MSVC)
        target_compile_options(${name} PRIVATE /W4 /WX)
    else ()
        target_compile_options(${name} PRIVATE -Wall -Wextra -Wpedantic -Wno-missing-field-initializers -Werror)
    endif ()
endfunction()

function(suppress_warnings_as_errors_sources)
    if (MSVC)
        # /w is not supported as a compile option; use warning level 0.
        set_source_files_properties(${ARGN} PROPERTIES COMPILE_OPTIONS "/W0")
    else ()
        set_source_files_properties(${ARGN} PROPERTIES COMPILE_OPTIONS "-w")
    endif ()
endfunction()

function(add_axiom_target name src)
    add_executable(${name} "${src}")
    set_warnings_as_errors(${name})
    target_link_libraries(${name} PRIVATE axiom)
    target_include_directories(${name} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ${AXIOM_INCLUDES})

endfunction()

function(add_axiom_example name src)
    add_axiom_target(${name} "${src}")

    add_custom_command(
            TARGET ${name} PRE_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${AXIOM_RESOURCES_DIR}
            ${CMAKE_CURRENT_BINARY_DIR}/resources
            COMMENT "Copying resources to target output directory"
    )
endfunction()

function(add_axiom_game name src res_dir)
    add_axiom_example(${name} ${src})

    add_custom_command(
            TARGET ${name} PRE_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${res_dir}
            ${CMAKE_BINARY_DIR}/resources
            COMMENT "Copying resources to target output directory"
    )
endfunction()

function(add_axiom_test name src)
    add_axiom_target(${name} ${src})
    add_test(NAME ${name} COMMAND ${name})

    add_custom_command(
            TARGET ${name} PRE_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_CURRENT_SOURCE_DIR}/test_resources
            ${CMAKE_CURRENT_BINARY_DIR}/test_resources
            COMMENT "Copying test_resources to target output directory"
    )

    add_custom_command(
            TARGET ${name} PRE_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/resources
            ${CMAKE_CURRENT_BINARY_DIR}/resources
            COMMENT "Copying resources to target output directory"
    )
endfunction()
