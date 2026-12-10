cmake_minimum_required(VERSION 3.21)
project(CampusRoute VERSION 0.2.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(CAMPUSROUTE_BUILD_GUI "Build Qt desktop application" ON)

add_library(campusroute_core STATIC
    src/core/Graph.cpp
    src/algorithms/BFS.cpp
    src/algorithms/DFS.cpp
    src/algorithms/Dijkstra.cpp
)
target_include_directories(campusroute_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_features(campusroute_core PUBLIC cxx_std_17)

add_executable(campusroute_cli src/cli.cpp)
target_link_libraries(campusroute_cli PRIVATE campusroute_core)

if(CAMPUSROUTE_BUILD_GUI)
    find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets Svg)
    qt_standard_project_setup()
    qt_add_executable(CampusRoute
        src/main.cpp
        src/ui/MainWindow.h
        src/ui/MainWindow.cpp
        src/ui/GraphView.h
        src/ui/GraphView.cpp
        src/ui/PanelExperimentos.h
        src/ui/PanelExperimentos.cpp
        src/ui/UiStyle.h
    )
    target_sources(CampusRoute PRIVATE resources/resources.qrc)
    target_link_libraries(CampusRoute PRIVATE Qt6::Widgets Qt6::Svg campusroute_core)
    set_target_properties(CampusRoute PROPERTIES AUTORCC ON WIN32_EXECUTABLE ON MACOSX_BUNDLE ON)
endif()

include(CTest)
if(BUILD_TESTING)
    foreach(module graph traversal dijkstra)
        add_executable(campusroute_${module}_tests tests/${module}_tests.cpp)
        target_link_libraries(campusroute_${module}_tests PRIVATE campusroute_core)
        add_test(NAME campusroute_${module}_tests COMMAND campusroute_${module}_tests)
    endforeach()
endif()
