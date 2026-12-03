add_executable(json_tests
    json.t.cpp
)

target_link_libraries(json_tests PRIVATE
    json
    GTest::gtest_main
)

add_test(NAME json_tests COMMAND $<TARGET_FILE:json_tests>)
