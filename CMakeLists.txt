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

# Optimize tool
add_executable(optimize optimize.cpp)
target_link_libraries(optimize PRIVATE OpenMP::OpenMP_CXX)

# Serial/OpenMP CPU solver
add_executable(mountainsolve_serial mountainsolve.cpp)
target_compile_definitions(mountainsolve_serial PUBLIC USE_OPENMP)
target_link_libraries(mountainsolve_serial PRIVATE OpenMP::OpenMP_CXX)

# Optional explicit OpenMP-perf solver on gcc/clang
if(NOT "${CMAKE_CXX_COMPILER_ID}" STREQUAL "NVHPC")
  add_executable(wavesolve_openmp wavesolve_openmp.cpp)
  target_link_libraries(wavesolve_openmp PRIVATE OpenMP::OpenMP_CXX)

  add_executable(mountainsolve_openmp mountainsolve.cpp)
  target_link_libraries(mountainsolve_openmp PRIVATE OpenMP::OpenMP_CXX)
  target_compile_definitions(mountainsolve_openmp PUBLIC USE_OPENMP)
endif()

