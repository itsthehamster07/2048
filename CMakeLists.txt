cmake_minimum_required(VERSION 3.10.0)
project(2048 VERSION 0.1.0 LANGUAGES C CXX)

# Adding Raylib
include(FetchContent)
set(FETCHCONTENT_QUIET FALSE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE) # don't build the supplied examples
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE) # don't build the supplied example games
set(GLFW_BUILD_WAYLAND ON CACHE BOOL "" FORCE) # enable wayland on linux
set(GLFW_BUILD_X11 OFF CACHE BOOL "" FORCE) # disable x11 on linux (switch these settings around as you please)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY "https://github.com/raysan5/raylib.git"
    GIT_TAG "master"
    GIT_PROGRESS TRUE
)

FetchContent_MakeAvailable(raylib)

add_executable(2048 
    main.cc
    include/piece.h
    include/headertoendallheaders.h
    src/piece.cc
    include/gameboard.h
    src/gameboard.cc
    include/constants.h
)

target_include_directories(2048 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(2048 PRIVATE raylib)

include(CTest)
enable_testing()

