cmake_minimum_required(VERSION 3.16)

project(plugin_launcher LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

if(WIN32 AND NOT DEFINED CMAKE_PREFIX_PATH)
  set(_qt_base "C:/Qt")
  set(_qt_candidates
      "${_qt_base}/6.10.1/msvc2022_64"
      "${_qt_base}/6.10.1/mingw_64")
  foreach(_candidate IN LISTS _qt_candidates)
    if(EXISTS "${_candidate}/lib/cmake/Qt6/Qt6Config.cmake")
      list(APPEND CMAKE_PREFIX_PATH "${_candidate}")
      break()
    endif()
  endforeach()
endif()

find_package(Qt6 COMPONENTS Widgets QUIET)
if(NOT Qt6_FOUND)
  find_package(Qt5 COMPONENTS Widgets REQUIRED)
  set(QT_PACKAGE Qt5)
else()
  set(QT_PACKAGE Qt6)
endif()

set(COMMON_INCLUDE_DIR ../../brick_game/common)

add_library(
    snake_backend SHARED
    ../../brick_game/snake/snake_api.cc
    ../../brick_game/snake/snake_game.cc)
target_include_directories(snake_backend PRIVATE ${COMMON_INCLUDE_DIR}
                                                 ../../brick_game/snake)
set_target_properties(snake_backend PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)

add_library(
    tetris_backend SHARED
    ../../brick_game/tetris/tetris.c
    ../../brick_game/tetris/field.c
    ../../brick_game/tetris/figures.c
    ../../brick_game/tetris/score.c
    ../../brick_game/tetris/storage.c)
target_include_directories(tetris_backend PRIVATE ${COMMON_INCLUDE_DIR}
                                                  ../../brick_game/tetris)
set_target_properties(tetris_backend PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)

add_executable(
    plugin_cli_launcher
    cli_launcher.cpp
    dynamic_game_loader.cc)
target_include_directories(plugin_cli_launcher PRIVATE ${COMMON_INCLUDE_DIR} .)

add_executable(
    plugin_desktop_launcher
    dynamic_game_loader.cc
    game_board_widget.cc
    desktop_main.cpp
    desktop_main_window.cc)
target_include_directories(plugin_desktop_launcher PRIVATE ${COMMON_INCLUDE_DIR}
                                                           .)
target_link_libraries(plugin_desktop_launcher PRIVATE ${QT_PACKAGE}::Widgets)
