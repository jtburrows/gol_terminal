cmake_minimum_required(VERSION 3.23)

project(GOL_Terminal)

include_directories(include)

add_subdirectory(src)

find_package(PkgConfig REQUIRED)
pkg_check_modules(NOTCURSES REQUIRED notcurses)
target_include_directories(${PROJECT_NAME} PRIVATE ${NOTCURSES_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} PRIVATE ${NOTCURSES_LIBRARIES})
target_link_directories(${PROJECT_NAME} PRIVATE ${NOTCURSES_LIBRARY_DIRS})

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
