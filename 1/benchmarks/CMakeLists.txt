add_executable(1_benchmarks
    src/bench_vecadd.cpp
)

target_link_libraries(1_benchmarks
    PRIVATE
        work1_core
        Eigen3::Eigen
        benchmark::benchmark_main
)