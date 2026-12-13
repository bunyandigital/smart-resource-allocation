cmake_minimum_required(VERSION 3.16)
project(SmartResourceAllocationOptimization LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

add_library(core STATIC
  src/product.cpp
  src/sorting.cpp
  src/selection.cpp
  src/knapsack.cpp
)
target_include_directories(core PUBLIC include)

add_executable(main src/main.cpp src/main_entry.cpp)
target_link_libraries(main PRIVATE core)

add_executable(tests tests/test_main.cpp)
target_link_libraries(tests PRIVATE core)

enable_testing()
add_test(NAME unit_tests COMMAND tests)

install(TARGETS main RUNTIME DESTINATION bin)
