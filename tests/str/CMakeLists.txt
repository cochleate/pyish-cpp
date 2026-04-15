# Build test executable
add_executable(str_tests str.t.cpp)
target_link_libraries(str_tests PRIVATE pycpp GTest::gtest_main)

# Register with CTest
add_test(NAME str_tests COMMAND $<TARGET_FILE:str_tests>)

# Optional: make test output colorful and verbose
set_tests_properties(str_tests PROPERTIES
    ENVIRONMENT "GTEST_COLOR=1"
    OUTPUT_ON_FAILURE TRUE
)
