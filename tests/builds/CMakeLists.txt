
include(${CMAKE_CURRENT_SOURCE_DIR}/test_build_params.cmake)


add_test(
    NAME VerifyNoCacheCarryover
    COMMAND ${CMAKE_COMMAND} 
    -DOSYNTH_TEST_WORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/carryover_test 
    -DOSYNTH_SOURCE_DIR=${CMAKE_SOURCE_DIR} 
    -P ${CMAKE_CURRENT_SOURCE_DIR}/test_no_carryover.cmake
)