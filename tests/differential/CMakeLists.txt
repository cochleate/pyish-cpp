# Differential tests: run pycpp operations on many inputs and compare every result with
# CPython. Registered only when a Python 3 interpreter is available.
find_package(Python3 COMPONENTS Interpreter)

if(Python3_Interpreter_FOUND)
    add_executable(differential_int_harness int_harness.cpp)
    target_link_libraries(differential_int_harness PRIVATE pycpp)
    add_test(NAME differential_int
        COMMAND ${Python3_EXECUTABLE} -I ${CMAKE_CURRENT_SOURCE_DIR}/check_int.py
                $<TARGET_FILE:differential_int_harness>)

    add_executable(differential_str_harness str_harness.cpp)
    target_link_libraries(differential_str_harness PRIVATE pycpp)
    add_test(NAME differential_str
        COMMAND ${Python3_EXECUTABLE} -I ${CMAKE_CURRENT_SOURCE_DIR}/check_str.py
                $<TARGET_FILE:differential_str_harness>)
else()
    message(STATUS "Python 3 not found: skipping differential tests")
endif()
