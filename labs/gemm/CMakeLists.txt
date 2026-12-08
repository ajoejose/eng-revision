add_executable(gemm_bench gemm.cpp)
target_compile_options(gemm_bench PRIVATE -O3 -march=native)
add_test(NAME gemm_correctness COMMAND gemm_bench --test)
