
cmake_minimum_required(VERSION 3.16)

project(ConcurrentMessageQueue)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

add_executable(ConcurrentMessageQueue
    src/main.cpp
    src/core/Message.cpp
    src/persistence/FileMessageStore.cpp
)

target_include_directories(ConcurrentMessageQueue PRIVATE include)

target_link_libraries(ConcurrentMessageQueue PRIVATE Threads::Threads)

if(MSVC)
    target_compile_options(ConcurrentMessageQueue PRIVATE /W4)
else()
    target_compile_options(ConcurrentMessageQueue PRIVATE -Wall -Wextra -Wpedantic)
endif()
