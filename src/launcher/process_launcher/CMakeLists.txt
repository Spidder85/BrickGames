cmake_minimum_required(VERSION 3.16)

project(process_launcher LANGUAGES CXX)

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

add_executable(process_cli_launcher cli_launcher.cpp)
add_executable(process_desktop_launcher desktop_main.cpp desktop_main_window.cc)

target_link_libraries(process_desktop_launcher PRIVATE ${QT_PACKAGE}::Widgets)
