add_executable(4_tests
    src/test_matmul.cpp
)

target_link_libraries(4_tests PRIVATE
    4_core
    GTest::gtest_main
    Eigen3::Eigen
)

include(GoogleTest)
gtest_discover_tests(4_tests)