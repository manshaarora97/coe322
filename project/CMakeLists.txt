cmake_minimum_required(VERSION 3.16)
project(pagerank CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(weblib src/web_lib.cpp)
target_include_directories(weblib PUBLIC src)

foreach(prog main1 walk pagerank tests)
  add_executable(${prog} src/${prog}.cpp)
  target_link_libraries(${prog} PRIVATE weblib)
endforeach()
