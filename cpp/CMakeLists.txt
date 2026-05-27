cmake_minimum_required(VERSION 3.10)
project(PixelMechBattle)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)

include_directories(${SDL2_INCLUDE_DIRS})

add_executable(pixel_mech_battle 
    src/main.cpp 
    src/Mech.cpp
)

target_link_libraries(pixel_mech_battle 
    ${SDL2_LIBRARIES} 
    SDL2_ttf
)
