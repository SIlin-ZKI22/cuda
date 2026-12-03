add_executable(2_tests
    src/test_matmul.cpp
)

target_link_libraries(2_tests PRIVATE
    2_core
    GTest::gtest_main
    Eigen3::Eigen
)

include(GoogleTest)
gtest_discover_tests(2_tests)