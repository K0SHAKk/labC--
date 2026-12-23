# Self-contained demo: no dependency on files from a local build directory.
if(NOT DEFINED PROGRAM OR NOT DEFINED DEMO_DIR)
    message(FATAL_ERROR "PROGRAM and DEMO_DIR must be specified")
endif()

file(MAKE_DIRECTORY "${DEMO_DIR}/nested")
file(WRITE "${DEMO_DIR}/original.txt" "Hello, duplicate files!\n")
file(WRITE "${DEMO_DIR}/copy.TXT" "Hello, duplicate files!\n")
file(WRITE "${DEMO_DIR}/nested/third.txt" "Hello, duplicate files!\n")
file(WRITE "${DEMO_DIR}/unique.txt" "Different file content!\n")

execute_process(
    COMMAND "${PROGRAM}" --scan-dir "${DEMO_DIR}" --depth -1
        --mask "*.txt" --block-size 4 --hash crc32
    RESULT_VARIABLE result
    OUTPUT_VARIABLE output
    ERROR_VARIABLE errors
)
if(NOT result STREQUAL "0")
    message(FATAL_ERROR "bayan failed: ${result}\n${errors}")
endif()

# Verify that all three duplicates, and only those files, were printed.
string(REPLACE "\r\n" "\n" output "${output}")
string(STRIP "${output}" output)
string(REPLACE "\n" ";" paths "${output}")
list(LENGTH paths count)
if(NOT count EQUAL 3)
    message(FATAL_ERROR "Expected three duplicate paths, got:\n${output}")
endif()
set(names)
foreach(path IN LISTS paths)
    get_filename_component(name "${path}" NAME)
    list(APPEND names "${name}")
endforeach()
list(SORT names)
if(NOT names STREQUAL "copy.TXT;original.txt;third.txt")
    message(FATAL_ERROR "Unexpected duplicate group:\n${output}")
endif()
message(STATUS "Demo passed:\n${output}")
