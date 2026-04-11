cmake_minimum_required(VERSION 3.16)

project(brick_game_desktop LANGUAGES C CXX)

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

if(QT_PACKAGE STREQUAL "Qt6")
  set(QT_DLL_PREFIX "Qt6")
else()
  set(QT_DLL_PREFIX "Qt5")
endif()

if(WIN32)
  if(QT_PACKAGE STREQUAL "Qt6")
    get_target_property(QT_QMAKE_EXECUTABLE Qt6::qmake IMPORTED_LOCATION)
  else()
    get_target_property(QT_QMAKE_EXECUTABLE Qt5::qmake IMPORTED_LOCATION)
  endif()
  get_filename_component(QT_BIN_DIR "${QT_QMAKE_EXECUTABLE}" DIRECTORY)
  get_filename_component(QT_ROOT_DIR "${QT_BIN_DIR}" DIRECTORY)
endif()

set(FRONTEND_SOURCES
    game_board_widget.cc
    main.cpp
    main_window.cc)

add_executable(
    snake_desktop
    ${FRONTEND_SOURCES}
    ../../brick_game/snake/snake_api.cc
    ../../brick_game/snake/snake_game.cc)

target_include_directories(
    snake_desktop
    PRIVATE
        ../../brick_game/common
        ../../brick_game/snake)

target_link_libraries(snake_desktop PRIVATE ${QT_PACKAGE}::Widgets)

add_executable(
    tetris_desktop
    ${FRONTEND_SOURCES}
    ../../brick_game/tetris/tetris.c
    ../../brick_game/tetris/field.c
    ../../brick_game/tetris/figures.c
    ../../brick_game/tetris/score.c
    ../../brick_game/tetris/storage.c)

target_include_directories(
    tetris_desktop
    PRIVATE
        ../../brick_game/common
        ../../brick_game/tetris)

target_link_libraries(tetris_desktop PRIVATE ${QT_PACKAGE}::Widgets)

function(deploy_qt_runtime target_name)
  if(WIN32)
    add_custom_command(
        TARGET ${target_name}
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:${target_name}>/platforms"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT_BIN_DIR}/${QT_DLL_PREFIX}Core$<$<CONFIG:Debug>:d>.dll"
                "${QT_BIN_DIR}/${QT_DLL_PREFIX}Gui$<$<CONFIG:Debug>:d>.dll"
                "${QT_BIN_DIR}/${QT_DLL_PREFIX}Widgets$<$<CONFIG:Debug>:d>.dll"
                "$<TARGET_FILE_DIR:${target_name}>"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT_ROOT_DIR}/plugins/platforms/qwindows$<$<CONFIG:Debug>:d>.dll"
                "$<TARGET_FILE_DIR:${target_name}>/platforms"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT_BIN_DIR}/d3dcompiler_47.dll"
                "$<TARGET_FILE_DIR:${target_name}>"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT_BIN_DIR}/opengl32sw.dll"
                "$<TARGET_FILE_DIR:${target_name}>"
        COMMENT "Copying Qt runtime files for ${target_name}")
  endif()
endfunction()

deploy_qt_runtime(snake_desktop)
deploy_qt_runtime(tetris_desktop)
