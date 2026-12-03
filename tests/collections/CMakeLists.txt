add_executable(collections_tests immutable_sequence.t.cpp mutable_sequence.t.cpp)

target_link_libraries(collections_tests PRIVATE
    pyish
    GTest::gtest_main
)

add_test(NAME collections_tests COMMAND $<TARGET_FILE:collections_tests>)

set_tests_properties(collections_tests PROPERTIES
    ENVIRONMENT "GTEST_COLOR=1"
    OUTPUT_ON_FAILURE TRUE
)
