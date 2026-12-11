#set(PROBE_TEST_PATH ${CMAKE_SOURCE_DIR}/probe/test_budget.py)
find_package(Python3 REQUIRED COMPONENTS Interpreter)

message(STATUS "Python executable:  ${Python3_EXECUTABLE}")
message(STATUS "Python version:     ${Python3_VERSION}")
message(STATUS "PROBE_TEST_PATH: ${PROBE_TEST_PATH}")

if(NOT Python3_Interpreter_FOUND)
    message(FATAL_ERROR "Error: Unable to find python3 Interpreter")
endif()

execute_process(
    COMMAND "${Python3_EXECUTABLE}" "${PROBE_TEST_PATH}"
    RESULT_VARIABLE ACTUAL_CODE
)

if(NOT ACTUAL_CODE EQUAL 0)
    message(FATAL_ERROR "Invalid code")
endif()