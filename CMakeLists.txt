cmake_minimum_required(VERSION 3.21)
project(CampusRoute VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

# Contract-only target until the team adds the implementations.
add_library(campusroute_core INTERFACE)
target_include_directories(campusroute_core INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
target_compile_features(campusroute_core INTERFACE cxx_std_17)

qt_add_executable(CampusRoute
    src/main.cpp
    src/ui/MainWindow.h
    src/ui/MainWindow.cpp
    src/ui/MainWindow.ui
)

target_link_libraries(CampusRoute PRIVATE Qt6::Widgets campusroute_core)
set_target_properties(CampusRoute PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)
