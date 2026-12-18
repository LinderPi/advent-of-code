cmake_minimum_required(VERSION 4.5)
project(advent-of-code CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(include)
include_directories(lib/graaf/include)
add_compile_options(-Wall -Wextra -Wpedantic)

file(GLOB days RELATIVE ${CMAKE_SOURCE_DIR} CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/20*/day*/main.cpp")
foreach(src ${days})
  get_filename_component(dir ${src} DIRECTORY)
  string(REPLACE "/" "_" target ${dir})
  add_executable(${target} ${src})
  target_compile_definitions(${target} PRIVATE AOC_DIR="${CMAKE_SOURCE_DIR}/${dir}")
endforeach()
