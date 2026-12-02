# Test suite CMake File
include(FetchContent)

# Enable testing for OSynth
enable_testing()

# Fetch Google Tests
FetchContent_Declare(
    googletest
    GIT_REPOSITORY  https://github.com/google/googletest.git
    GIT_TAG     063de7e9578f82b369302001269680b4b1553359
)

# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Test Sources
set(synthTestSources
    classes/oscillatorTests.cpp
    classes/configTests.cpp
    classes/gainTests.cpp
    classes/engineTests.cpp
    classes/parameterTests.cpp
    classes/smoothableFloatTests.cpp
    classes/synthNodeTests.cpp

    linkerTests.cpp

    structures/SPSCQueueTests.cpp
    structures/HistoryQueueTests.cpp
    )
add_executable(testSynthCore ${synthTestSources})

target_link_libraries(
    testSynthCore
    PRIVATE
    osynth_core
    GTest::gtest_main
)

# Testing build when custom config values are passed in
include(GoogleTest)
gtest_discover_tests(testSynthCore)


# Restore Exceptions and RTTI for testing
# This enables testing to throw exceptions when the library itself cannot.
#[[if(MSVC)
    target_compile_options(osynth_core PRIVATE
        /EH # Disable Exceptions
        /GR    # Disable RTTI
    )
    # turn off exceptions in the Microsoft Standard Library (STL)
    target_compile_definitions(osynth_core PRIVATE _HAS_EXCEPTIONS=1)
endif()
]]
add_subdirectory(builds)