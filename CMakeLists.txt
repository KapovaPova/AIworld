cmake_minimum_required(VERSION 4.4)
project(main)

set(CMAKE_CXX_STANDARD 23)

include(FetchContent)
FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
)
FetchContent_MakeAvailable(raylib)

add_executable(main main.cpp
        brain.h
        creature.h
        world.cpp
        world.h
        render.cpp
        render.h
        random_brain.h
        random_brain.cpp
        food.h
        seeker_brain.cpp
        seeker_brain.h
        neural_brain.cpp
        neural_brain.h)

target_link_libraries(main PRIVATE raylib)