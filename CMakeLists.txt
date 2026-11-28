cmake_minimum_required(VERSION 3.10)

project(Hammurabi LANGUAGES CXX)

add_executable(hammurabi
    main.cpp
    cli.hpp
    endianness.hpp
    game.hpp
    gamestate.hpp
    resources.hpp
)

set_target_properties(hammurabi PROPERTIES
    CXX_STANDARD 11
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

if(MSVC)
    target_compile_options(hammurabi PRIVATE /W4 /utf-8)
else()
    target_compile_options(hammurabi PRIVATE -Wall -Wextra -Wpedantic)
endif()
