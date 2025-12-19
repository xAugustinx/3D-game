cmake_minimum_required(VERSION 4.2)
project(Easy3DGame C)
set(CMAKE_C_STANDARD 11)
add_executable(Easy3DGame main.c)

find_package(SDL2 REQUIRED)
target_link_libraries(Easy3DGame ${SDL2_LIBRARIES} m)
