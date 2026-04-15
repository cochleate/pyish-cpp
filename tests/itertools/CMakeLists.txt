add_executable(itertools_tests itertools.t.cpp)

target_link_libraries(itertools_tests PRIVATE
    pycpp
    GTest::gtest_main
)

add_test(NAME itertools_tests COMMAND $<TARGET_FILE:itertools_tests>)

set_tests_properties(itertools_tests PROPERTIES
    ENVIRONMENT "GTEST_COLOR=1"
    OUTPUT_ON_FAILURE TRUE
)
