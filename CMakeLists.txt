cmake_minimum_required(VERSION 3.15)
project(QuanLyThuVien LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB SOURCES ${CMAKE_SOURCE_DIR}/src/*.cpp)
add_executable(QuanLyThuVien ${SOURCES})
target_include_directories(QuanLyThuVien PRIVATE ${CMAKE_SOURCE_DIR}/include)

if(MSVC)
    target_compile_options(QuanLyThuVien PRIVATE /W4 /utf-8)
else()
    target_compile_options(QuanLyThuVien PRIVATE -Wall -Wextra -pedantic)
endif()
