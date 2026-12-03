add_executable(exceptions_tests exceptions.t.cpp)

target_link_libraries(exceptions_tests PRIVATE
    pyish
    GTest::gtest_main
)

add_test(NAME exceptions_tests COMMAND $<TARGET_FILE:exceptions_tests>)

set_tests_properties(exceptions_tests PROPERTIES
    ENVIRONMENT "GTEST_COLOR=1"
    OUTPUT_ON_FAILURE TRUE
)
