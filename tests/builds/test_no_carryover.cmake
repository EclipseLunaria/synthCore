set(TEST_DIR "${CMAKE_CURRENT_BINARY_DIR}/carryover_test")
file(REMOVE_RECURSE "${TEST_DIR}")

message(STATUS "OSynth Core: Carryover test")

message(STATUS "Building test build with max voice override.")
# configure with override
execute_process(
    COMMAND ${CMAKE_COMMAND} -S "${OSYNTH_SOURCE_DIR}" -B "${OSYNTH_TEST_WORK_DIR}" -DOSYNTH_MAX_VOICES=10
    RESULT_VARIABLE res1
    OUTPUT_VARIABLE out1
    ERROR_VARIABLE err1
)

message(STATUS "Override build output: ${out1}")

if(NOT res1 EQUAL 0)
    message(FATAL_ERROR "Override build error: ${err1}")
endif()

# configure without override
execute_process(
    COMMAND ${CMAKE_COMMAND} -S "${OSYNTH_SOURCE_DIR}" -B "${OSYNTH_TEST_WORK_DIR}"
    RESULT_VARIABLE res2
)



#check the resulting CMakeLists.txt to assert OSYNTH_MAX_VOICES was unset
file(STRINGS "${TEST_DIR}/CMakeCache.txt" cache_lines REGEX "^OSYNTH_MAX_VOICES:")
if (cache_lines MATCHES 10)
    message(FATAL_ERROR "OSynth Core: CMake Failed to unset the cached variable for 'OSYNTH_MAX_VOICES'")
endif()