cmake_minimum_required (VERSION 3.8)

project(control-2)

set(CMAKE_CXX_STANDARD 20)

if(MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /WX") # CMake already contains W3 in its flags
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Werror -Wextra-semi -O1 -g -fsanitize=address -fno-omit-frame-pointer -Wno-uninitialized")
endif()

add_executable(task-1-test src/expression.cpp src/test_task_1.cpp)
add_executable(task-1-properties-test src/expression.cpp src/test_task_1_properties.cpp)

add_executable(task-1-5-test src/expression.cpp src/test_task_1_5.cpp)
add_executable(task-1-5-properties-test src/expression.cpp src/test_task_1_5_properties.cpp)

add_executable(task-2-test src/expression.cpp src/test_task_2.cpp)
add_executable(task-2-properties-test src/expression.cpp src/test_task_2_properties.cpp)

add_executable(task-3-test src/expression.cpp src/test_task_3.cpp)
add_executable(task-3-allocations-test src/expression.cpp src/custom_new_delete.cpp src/test_task_3_allocations.cpp)
target_compile_options(task-3-allocations-test PRIVATE -DWITH_MEM_CHECK)
