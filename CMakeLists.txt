cmake_minimum_required(VERSION 3.16)
project(maratona_algoritmos LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(ALGO_SANITIZE "Build with AddressSanitizer + UndefinedBehaviorSanitizer" OFF)
option(ALGO_WERROR "Treat warnings as errors" ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Header-only algorithm library.
add_library(algo INTERFACE)
target_include_directories(algo INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_library(algo_warnings INTERFACE)
target_compile_options(algo_warnings INTERFACE -Wall -Wextra -Wpedantic -Wshadow -Wconversion
                                               -Wno-sign-conversion)
if(ALGO_WERROR)
  target_compile_options(algo_warnings INTERFACE -Werror)
endif()
if(ALGO_SANITIZE)
  target_compile_options(algo_warnings INTERFACE -fsanitize=address,undefined -fno-omit-frame-pointer
                                                 -fno-sanitize-recover=all)
  target_link_options(algo_warnings INTERFACE -fsanitize=address,undefined)
endif()

enable_testing()

# --- Problems: each problems/<id>/main.cpp becomes an executable; each sample is a CTest test.
file(GLOB PROBLEM_DIRS LIST_DIRECTORIES true ${CMAKE_CURRENT_SOURCE_DIR}/problems/*)
foreach(dir ${PROBLEM_DIRS})
  if(EXISTS ${dir}/main.cpp)
    get_filename_component(pid ${dir} NAME)
    set(target "p${pid}")
    add_executable(${target} ${dir}/main.cpp)
    target_link_libraries(${target} PRIVATE algo algo_warnings)
    file(GLOB inputs ${dir}/samples/*.in)
    foreach(in ${inputs})
      get_filename_component(case ${in} NAME_WE)
      add_test(NAME sample/${pid}/${case}
               COMMAND ${CMAKE_COMMAND} -DEXE=$<TARGET_FILE:${target}> -DINPUT=${in}
                       -DEXPECTED=${dir}/samples/${case}.out -P ${CMAKE_CURRENT_SOURCE_DIR}/cmake/RunSample.cmake)
      set_tests_properties(sample/${pid}/${case} PROPERTIES LABELS sample)
    endforeach()
  endif()
endforeach()

# --- Randomized stress tests (fast implementation vs. brute force).
foreach(suite graph dp ds strings math)
  add_executable(stress_${suite} tests/stress/stress_${suite}.cpp)
  target_link_libraries(stress_${suite} PRIVATE algo algo_warnings)
  add_test(NAME stress/${suite} COMMAND stress_${suite})
  set_tests_properties(stress/${suite} PROPERTIES LABELS stress TIMEOUT 300)
endforeach()

# --- Benchmarks (not a test; run ./build/bench).
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/bench/bench.cpp)
  add_executable(bench bench/bench.cpp)
  target_link_libraries(bench PRIVATE algo algo_warnings)
endif()
