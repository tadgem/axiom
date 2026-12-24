if(NOT DEFINED AXIOM_SOURCE_DIR)
    message(FATAL_ERROR "AXIOM_SOURCE_DIR must be provided")
endif()

find_program(AXIOM_CLANG_FORMAT NAMES clang-format REQUIRED)

set(AXIOM_FORMAT_FILES "")
foreach(AXIOM_FORMAT_DIR
        axiom/include
        axiom/src
        games
        examples
        tests)
    file(GLOB_RECURSE _axiom_format_files
            "${AXIOM_SOURCE_DIR}/${AXIOM_FORMAT_DIR}/*.cpp"
            "${AXIOM_SOURCE_DIR}/${AXIOM_FORMAT_DIR}/*.hpp"
            "${AXIOM_SOURCE_DIR}/${AXIOM_FORMAT_DIR}/*.h")
    list(APPEND AXIOM_FORMAT_FILES ${_axiom_format_files})
endforeach()

list(SORT AXIOM_FORMAT_FILES)

if(AXIOM_FORMAT_IN_PLACE)
    execute_process(
            COMMAND ${AXIOM_CLANG_FORMAT} -i ${AXIOM_FORMAT_FILES}
            WORKING_DIRECTORY ${AXIOM_SOURCE_DIR}
            RESULT_VARIABLE _axiom_format_result
            OUTPUT_VARIABLE _axiom_format_output
            ERROR_VARIABLE _axiom_format_error)
    if(NOT _axiom_format_result EQUAL 0)
        message(FATAL_ERROR "${_axiom_format_output}${_axiom_format_error}")
    endif()
else()
    execute_process(
            COMMAND ${AXIOM_CLANG_FORMAT} --dry-run --Werror ${AXIOM_FORMAT_FILES}
            WORKING_DIRECTORY ${AXIOM_SOURCE_DIR}
            RESULT_VARIABLE _axiom_format_result
            OUTPUT_VARIABLE _axiom_format_output
            ERROR_VARIABLE _axiom_format_error)
    if(NOT _axiom_format_result EQUAL 0)
        message(FATAL_ERROR "Formatting check failed:\n${_axiom_format_output}${_axiom_format_error}")
    endif()
endif()
