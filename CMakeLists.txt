cmake_minimum_required(VERSION 3.16)
project(Bookstore LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(code
    main.cpp
    src/Parser.cpp
    src/BlockList.cpp
    src/AccountSystem.cpp
    src/BookSystem.cpp
    src/LogSystem.cpp
    src/System.cpp
)

target_include_directories(code PRIVATE include)
