cmake_minimum_required(VERSION 3.10)

project(threadpoolxx VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(threadpoolxx src/main.cpp src/ThreadPool.cpp)

#target_link_libraries(my_project PRIVATE Threads::Threads)
