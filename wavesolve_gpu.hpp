
cmake_minimum_required(VERSION 3.20)
set(CMAKE_CXX_FLAGS_RELEASE "-Ofast -DNDEBUG -march=native -mtune=native" CACHE STRING "" FORCE)
project(MountainRange CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}")        
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_SOURCE_DIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_SOURCE_DIR}")  

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Choose Release or Debug" FORCE)
endif()

find_package(OpenMP REQUIRED)

include_directories(.)
set(COMMON_INCLUDES MountainRange.hpp WaveOrthotope.hpp binary_io.hpp)

add_executable(optimize optimize.cpp)
target_link_libraries(optimize PRIVATE OpenMP::OpenMP_CXX)       

# Always build serial version
add_executable(mountainsolve_serial mountainsolve.cpp ${COMMON_INCLUDES})
target_compile_definitions(mountainsolve_serial PUBLIC USE_OPENMP)

# Only build OpenMP versions when NOT using NVHPC
if(NOT "${CMAKE_CXX_COMPILER_ID}" STREQUAL "NVHPC")
  add_executable(wavesolve_openmp wavesolve_openmp.cpp ${COMMON_INCLUDES})
  target_link_libraries(wavesolve_openmp PRIVATE OpenMP::OpenMP_CXX)

  add_executable(mountainsolve_openmp mountainsolve.cpp ${COMMON_INCLUDES})
  target_link_libraries(mountainsolve_openmp PRIVATE OpenMP::OpenMP_CXX)
  target_compile_definitions(mountainsolve_openmp PUBLIC USE_OPENMP)
endif()

# GPU build under NVHPC
if("${CMAKE_CXX_COMPILER_ID}" STREQUAL "NVHPC")
  message("-- Found nvc++, will build mountainsolve_gpu")        
  set(NVCXX_COMPUTE_CAPABILITY "60" CACHE STRING "GPU compute capability")
  add_executable(mountainsolve_gpu mountainsolve.cpp wavesolve_gpu.hpp ${COMMON_INCLUDES})
  target_compile_options(mountainsolve_gpu PRIVATE -stdpar=gpu -gpu=cc${NVCXX_COMPUTE_CAPABILITY})
  target_link_options(mountainsolve_gpu PRIVATE -stdpar=gpu -gpu=cc${NVCXX_COMPUTE_CAPABILITY})
  target_compile_definitions(mountainsolve_gpu PUBLIC USE_GPU)   
else()
  message("-- nvc++ not detected, mountainsolve_gpu disabled")   
endif()
