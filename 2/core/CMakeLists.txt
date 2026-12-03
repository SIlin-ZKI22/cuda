add_library(2_core STATIC
    src/matmul.cu
)

target_include_directories(2_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(2_core PUBLIC work1_core)

set_target_properties(2_core PROPERTIES
    CUDA_SEPARABLE_COMPILATION ON
)