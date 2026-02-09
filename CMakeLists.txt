cmake_minimum_required(VERSION 3.22)
project(Labwork7 LANGUAGES CXX)

add_executable(Labwork7 main.cpp structs.h JsonConvert.cpp JsonConvert.h WindowDraw.cpp WindowDraw.h)

find_package(cpr CONFIG REQUIRED)
target_link_libraries(Labwork7 PRIVATE cpr::cpr)
find_package(nlohmann_json CONFIG REQUIRED)
target_link_libraries(Labwork7 PRIVATE nlohmann_json::nlohmann_json)

set(CURSES_NEED_NCURSES TRUE)
find_package(Curses REQUIRED)
include_directories(${CURSES_INCLUDE_DIRS})
#target_compile_options(Labwork7 ${CURSES_CFLAGS})
target_link_libraries(Labwork7 PRIVATE ${CURSES_LIBRARIES})