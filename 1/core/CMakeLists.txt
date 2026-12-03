add_executable(1_tests
    src/test_vecadd.cpp
)

target_link_libraries(1_tests
    PRIVATE
        1_core
        Eigen3::Eigen
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(1_tests)