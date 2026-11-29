cmake_minimum_required(VERSION 3.16)
project(lab2 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab2
    main.cpp
    Train.cpp
    Schedule.cpp
    Quotes.cpp
    LabException.cpp
)
