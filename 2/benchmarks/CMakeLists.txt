add_executable(2_benchmarks
    src/bench_matmul.cpp
)

target_link_libraries(2_benchmarks PRIVATE
    2_core
    benchmark::benchmark_main
    Eigen3::Eigen
)