cmake_minimum_required(VERSION 3.16)
project(chess_game VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(chess_core
    src/core/game.cpp
    src/core/piece.cpp
    src/core/types.cpp
)
target_include_directories(chess_core PUBLIC include)

if(MSVC)
    target_compile_options(chess_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(chess_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

option(CHESS_BUILD_GUI "Build the Qt desktop application" ON)
if(CHESS_BUILD_GUI)
    find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

    add_executable(chess_game
        src/app/main.cpp
        src/gui/chess_board_scene.cpp
        src/gui/chess_board_scene.h
        src/gui/chess_window.cpp
        src/gui/chess_window.h
        src/gui/dialogs.cpp
        src/gui/dialogs.h
        resources/pieces.qrc
    )
    target_include_directories(chess_game PRIVATE src/gui)
    target_link_libraries(chess_game PRIVATE chess_core Qt6::Core Qt6::Gui Qt6::Widgets)
    set_target_properties(chess_game PROPERTIES AUTOMOC ON AUTORCC ON)

    if(MSVC)
        target_compile_options(chess_game PRIVATE /Zc:__cplusplus /permissive-)
    endif()
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(chess_rule_tests tests/rule_tests.cpp)
    target_link_libraries(chess_rule_tests PRIVATE chess_core)
    add_test(NAME chess_rule_tests COMMAND chess_rule_tests)

    add_executable(chess_full_game_tests tests/full_game_tests.cpp)
    target_link_libraries(chess_full_game_tests PRIVATE chess_core)
    add_test(NAME chess_full_game_tests COMMAND chess_full_game_tests)
endif()
