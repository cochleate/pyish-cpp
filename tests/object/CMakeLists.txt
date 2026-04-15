add_executable(object_tests object.t.cpp)

# Link only pycpp and gtest — pycpp handles includes automatically
target_link_libraries(object_tests PRIVATE
    pycpp
    GTest::gtest_main
)

add_test(NAME object_tests COMMAND $<TARGET_FILE:object_tests>)

# Verbose test output
set_tests_properties(object_tests PROPERTIES
    ENVIRONMENT "GTEST_COLOR=1"
    OUTPUT_ON_FAILURE TRUE
)

