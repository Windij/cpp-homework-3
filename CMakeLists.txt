cmake_minimum_required(VERSION 3.20)
project(cpp_homework_3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab_journal 01-lab-journal/main.cpp)
add_executable(universal_pair 02-universal-pair/main.cpp)
add_executable(draft 03-draft/main.cpp)
add_executable(request_filter 04-request-filter/main.cpp)
add_executable(resource_guard 05-resource-guard/main.cpp)
