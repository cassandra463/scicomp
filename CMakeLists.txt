cmake_minimum_required(VERSION 3.23)
project(WaveGPU LANGUAGES CXX)

set(CMAKE_CXX_COMPILER nvc++)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include the source directory so headers are found
include_directories(${CMAKE_SOURCE_DIR}/src)

add_executable(wavesolve_gpu
    src/wavesolve_gpu.cpp
    src/gpu_step.hpp
    src/binary_io.hpp
    src/binary_io_wo.hpp
    src/two_d_range.hpp
    src/cartesian_product.hpp
)

target_compile_options(wavesolve_gpu PRIVATE
    -O3
    -fast
    -stdpar=gpu
    -gpu=cc60
    -Minfo=accel
)

target_link_options(wavesolve_gpu PRIVATE
    -stdpar
)
