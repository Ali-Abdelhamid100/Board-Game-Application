cmake_minimum_required(VERSION 3.16)
project(BoardGames LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Takes every .cpp and .h in this folder (GUI files and game files)
file(GLOB SOURCES *.cpp *.h)
# console.cpp has its own main(), so leave it out of the GUI build
list(FILTER SOURCES EXCLUDE REGEX "/console\\.cpp$")

add_executable(BoardGames WIN32 ${SOURCES})
target_link_libraries(BoardGames PRIVATE Qt6::Widgets)

if(MSVC)
    target_compile_options(BoardGames PRIVATE /utf-8)
endif()