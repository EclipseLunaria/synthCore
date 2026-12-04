
add_executable(compile_check ${CMAKE_CURRENT_SOURCE_DIR}/compile_check.cpp)
target_link_libraries(compile_check PRIVATE osynth_core)
# Fix in new branch
#[[
add_test(NAME cfg_max_voices_8
    COMMAND ${CMAKE_CTEST_COMMAND}
        --build-and-test "${PROJECT_SOURCE_DIR}" "${CMAKE_BINARY_DIR}/cfg/mv8"
        --build-generator "${CMAKE_GENERATOR}"
        --build-target compile_check
        --build-options -DOSYNTH_MAX_VOICES=8
    )
add_test(NAME cfg_q_not_power_of_2
    COMMAND ${CMAKE_CTEST_COMMAND}
        --build-and-test "${PROJECT_SOURCE_DIR}" "${CMAKE_BINARY_DIR}/cfg/qnp2"
        --build-generator "${CMAKE_GENERATOR}"
        --build-target compile_check
        --build-options -DOSYNTH_COMMAND_QUEUE_SIZE=5
)
set_tests_properties(cfg_q_not_power_of_2 PROPERTIES
    WILL_FAIL TRUE
)

add_test(NAME cfg_q_not_0
    COMMAND ${CMAKE_CTEST_COMMAND}
        --build-and-test "${PROJECT_SOURCE_DIR}" "${CMAKE_BINARY_DIR}/cfg/qn0"
        --build-generator "${CMAKE_GENERATOR}"
        --build-target compile_check
        --build-options -DOSYNTH_COMMAND_QUEUE_SIZE=0
    )

set_tests_properties(cfg_q_not_0 PROPERTIES
    WILL_FAIL TRUE
)

add_test(NAME cfg_param_not_negative
    COMMAND ${CMAKE_CTEST_COMMAND}
        --build-and-test "${PROJECT_SOURCE_DIR}" "${CMAKE_BINARY_DIR}/cfg/pnn"
        --build-generator "${CMAKE_GENERATOR}"
        --build-target compile_check
        --build-options -DOSYNTH_MAX_VOICES=-1
)

set_tests_properties(cfg_param_not_negative PROPERTIES
    WILL_FAIL TRUE
)

# Additional tests for other profile parameters can be added below as needed.

add_test(NAME cfg_cache_line_size_not_power_of_2
    COMMAND ${CMAKE_CTEST_COMMAND}
        --build-and-test "${PROJECT_SOURCE_DIR}" "${CMAKE_BINARY_DIR}/cfg/clnp2"
        --build-generator "${CMAKE_GENERATOR}"
        --build-target compile_check
        --build-options -DOSYNTH_CACHE_LINE_SIZE=3
    )

set_tests_properties(cfg_cache_line_size_not_power_of_2 PROPERTIES
    WILL_FAIL TRUE
)

add_test(NAME cfg_cache_line_size_0
    COMMAND ${CMAKE_CTEST_COMMAND}
        --build-and-test "${PROJECT_SOURCE_DIR}" "${CMAKE_BINARY_DIR}/cfg/cl0"
        --build-generator "${CMAKE_GENERATOR}"
        --build-target compile_check
        --build-options -DOSYNTH_CACHE_LINE_SIZE=0
    )

set_tests_properties(cfg_cache_line_size_0 PROPERTIES
    WILL_FAIL TRUE
)

add_test(NAME cfg_override_every
    COMMAND ${CMAKE_CTEST_COMMAND}
        --build-and-test "${PROJECT_SOURCE_DIR}" "${CMAKE_BINARY_DIR}/cfg/oe"
        --build-generator "${CMAKE_GENERATOR}"
        --build-target compile_check
        --build-options -DOSYNTH_MAX_VOICES=8 -DOSYNTH_MAX_BLOCK_SIZE=512 -DOSYNTH_WAVETABLE_LENGTH=1024 -DOSYNTH_OVERSAMPLING_FACTOR=4 -DOSYNTH_COMMAND_QUEUE_SIZE=8 -DOSYNTH_CACHE_LINE_SIZE=64
    )
}
]]