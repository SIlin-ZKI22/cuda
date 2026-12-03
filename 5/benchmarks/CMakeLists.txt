add_executable(5_tests
    src/test_matmul.cpp
)

target_link_libraries(5_tests PRIVATE
    5_core
    GTest::gtest_main
    Eigen3::Eigen
)

include(GoogleTest)
gtest_discover_tests(5_tests)