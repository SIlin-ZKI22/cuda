add_executable(3_tests
    src/test_matmul.cpp
)

target_link_libraries(3_tests PRIVATE
    3_core
    GTest::gtest_main
    Eigen3::Eigen
)

include(GoogleTest)
gtest_discover_tests(3_tests)