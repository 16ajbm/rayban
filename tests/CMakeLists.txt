cmake_minimum_required(VERSION 3.15)
set(CMAKE_CXX_STANDARD 17)

set(TEST_EXECUTABLE rayban_tests)

add_executable(${TEST_EXECUTABLE} tests.cpp)

target_link_libraries(${TEST_EXECUTABLE} ${Boost_LIBRARIES})

target_include_directories(${TEST_EXECUTABLE} PRIVATE
    ${Boost_INCLUDE_DIRS}
    ${CMAKE_SOURCE_DIR}/include
)

add_test(NAME TupleTests COMMAND ${TEST_EXECUTABLE} --run_test=TupleTests)
add_test(NAME CanvasTests COMMAND ${TEST_EXECUTABLE} --run_test=CanvasTests)
add_test(NAME MatrixTests COMMAND ${TEST_EXECUTABLE} --run_test=MatrixTests)
add_test(NAME OperationsTests COMMAND ${TEST_EXECUTABLE} --run_test=OperationsTests)