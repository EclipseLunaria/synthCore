find_package(Python3 REQUIRED COMPONENTS Interpreter)

message(STATUS "Python executable:  ${Python3_EXECUTABLE}")
message(STATUS "Python version:     ${Python3_VERSION}")
message(STATUS "Python args: ${PY_ARGS}")

if(NOT Python3_Interpreter_FOUND)
    message(FATAL_ERROR "Error: Unable to find python3 Interpreter")
endif()

execute_process(
    COMMAND ${Python3_EXECUTABLE} ${PY_ARGS}
    RESULT_VARIABLE ACTUAL_CODE
)

if(NOT ACTUAL_CODE EQUAL 0)
    message(FATAL_ERROR "Invalid code: Expected exit code 0, got ${ACTUAL_CODE}")
endif()