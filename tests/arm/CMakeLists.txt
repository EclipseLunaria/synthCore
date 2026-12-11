
add_executable(budget_test ${CMAKE_CURRENT_SOURCE_DIR}/probe/test_probe.cpp)

target_compile_options(budget_test PRIVATE -fno-exceptions -fno-rtti)
target_link_libraries(budget_test PRIVATE OSynth::Core)
target_link_options(budget_test PRIVATE
    "LINKER:-Map=${CMAKE_CURRENT_BINARY_DIR}/budget_test.map")
add_test(
    NAME CheckArmBuildBudgets
    COMMAND ${CMAKE_COMMAND}
        -DOSYNTH_PROFILE="lite"
        -DPROBE_TEST_PATH=${CMAKE_CURRENT_SOURCE_DIR}/probe/test_budget.py
        -P ${CMAKE_CURRENT_SOURCE_DIR}/CheckArmBuildBudgets.cmake
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}

)

add_test(
    NAME CheckForbiddenSymbols
    COMMAND ${CMAKE_COMMAND}
    "-DPY_ARGS=${CMAKE_SOURCE_DIR}/tests/arm/probe/check_forbidden_symbols.py;-a;--binary;${CMAKE_BINARY_DIR}/tests/arm/budget_test"
    -P ${CMAKE_SOURCE_DIR}/cmake/scripts/ExecutePythonScript.cmake
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)