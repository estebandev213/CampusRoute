cmake_minimum_required(VERSION 3.21)
project(CampusRoute VERSION 1.0.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(CAMPUSROUTE_BUILD_GUI "Build Qt desktop application" ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

add_library(campusroute_core STATIC
    src/core/Graph.cpp
    src/core/GeneradorGrafos.cpp
    src/algorithms/BFS.cpp
    src/algorithms/DFS.cpp
    src/algorithms/Dijkstra.cpp
)
target_include_directories(campusroute_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_features(campusroute_core PUBLIC cxx_std_17)

add_executable(campusroute_cli src/cli.cpp)
target_link_libraries(campusroute_cli PRIVATE campusroute_core)

find_package(Git QUIET)
set(benchmark_header "${CMAKE_CURRENT_BINARY_DIR}/generated/BenchmarkVersion.h")
add_custom_target(campusroute_benchmark_version
    COMMAND "${CMAKE_COMMAND}" "-DGIT=${GIT_EXECUTABLE}"
            "-DFUENTES=${CMAKE_CURRENT_SOURCE_DIR}" "-DCABECERA=${benchmark_header}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/BenchmarkVersion.cmake"
    BYPRODUCTS "${benchmark_header}"
    VERBATIM
)
add_executable(campusroute_benchmark src/experiments/main.cpp src/experiments/Benchmark.cpp)
add_dependencies(campusroute_benchmark campusroute_benchmark_version)
target_include_directories(campusroute_benchmark PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/generated")
target_compile_definitions(campusroute_benchmark PRIVATE
    CAMPUSROUTE_COMPILER="${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}"
    CAMPUSROUTE_CONFIGURATION="$<CONFIG>"
)
target_link_libraries(campusroute_benchmark PRIVATE campusroute_core)
if(WIN32)
    target_link_libraries(campusroute_benchmark PRIVATE advapi32)
endif()

if(CAMPUSROUTE_BUILD_GUI)
    find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets Svg)
    qt_add_executable(CampusRoute
        src/main.cpp
        src/ui/MainWindow.h
        src/ui/MainWindow.cpp
        src/ui/GraphView.h
        src/ui/GraphView.cpp
        src/ui/PanelExperimentos.h
        src/ui/PanelExperimentos.cpp
        src/ui/UiStyle.h
        resources/resources.qrc
    )
    target_link_libraries(CampusRoute PRIVATE Qt6::Widgets Qt6::Svg campusroute_core)
    set_target_properties(CampusRoute PROPERTIES AUTORCC ON WIN32_EXECUTABLE ON MACOSX_BUNDLE ON)
endif()

include(CTest)
if(BUILD_TESTING)
    foreach(module graph traversal dijkstra generador rangos)
        add_executable(campusroute_${module}_tests tests/${module}_tests.cpp)
        target_link_libraries(campusroute_${module}_tests PRIVATE campusroute_core)
        add_test(NAME campusroute_${module}_tests COMMAND campusroute_${module}_tests)
    endforeach()
    add_test(NAME campusroute_benchmark_export
        COMMAND "${CMAKE_COMMAND}"
            "-DBENCHMARK=$<TARGET_FILE:campusroute_benchmark>"
            "-DSALIDA=${CMAKE_CURRENT_BINARY_DIR}/benchmark-ctest/$<CONFIG>"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/benchmark_export.cmake"
    )
    if(CAMPUSROUTE_BUILD_GUI)
        add_test(NAME campusroute_gui_smoke COMMAND CampusRoute --smoke-test)
        set_tests_properties(campusroute_gui_smoke PROPERTIES
            ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
            TIMEOUT 15
        )
    endif()
endif()
