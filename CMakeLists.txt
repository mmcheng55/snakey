cmake_minimum_required(VERSION 3.31)
project(snakey)

set(CURSES_NEED_NCURSES TRUE)
find_package(Curses REQUIRED)
add_library(Curses::Curses INTERFACE IMPORTED)
set_target_properties(
    Curses::Curses PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${CURSES_INCLUDE_DIR}"
    INTERFACE_LINK_LIBRARIES "${CURSES_LIBRARIES}"
)

set(CMAKE_CXX_STANDARD 20)

add_executable(snakey main.cpp
        screens.cpp
        screens.h
        define.h
        game/game.cpp
        game/game.h
        game/snake.cpp
        game/food.cpp
)
target_link_libraries(snakey PRIVATE Curses::Curses)