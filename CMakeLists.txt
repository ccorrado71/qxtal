cmake_minimum_required(VERSION 3.20)

project(qxtal VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

option(WITH_OPENBABEL "Build the OpenBabel-based I/O layer (src/io) and the test MainWindow" OFF)

find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets OpenGL OpenGLWidgets)

# ---------------------------------------------------------------------------
# qxtal_core — the widget, no external dependencies besides Qt
# ---------------------------------------------------------------------------
add_library(qxtal_core
    src/core/MoleculeData.h
    src/core/QXtalWidget.h
    src/core/QXtalWidget.cpp
    src/core/ShaderProgram.h
    src/core/ShaderProgram.cpp
)
# GLSL sources embedded in the library, served at :/qxtal/shaders/...
qt_add_resources(qxtal_core "qxtal_shaders"
    PREFIX "/qxtal"
    FILES
        shaders/triangle.vert
        shaders/triangle.frag
)
target_include_directories(qxtal_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/core)
target_link_libraries(qxtal_core PUBLIC Qt6::Widgets Qt6::OpenGL Qt6::OpenGLWidgets)

# Minimal example, depends on qxtal_core only
add_subdirectory(examples/standalone)

# ---------------------------------------------------------------------------
# qxtal_io — file loading through OpenBabel (optional)
# ---------------------------------------------------------------------------
if(WITH_OPENBABEL)
    # OpenBabel3Config.cmake on several distros exports an empty include dir,
    # so locate headers and library directly.
    find_path(OPENBABEL_INCLUDE_DIR openbabel/mol.h
        PATH_SUFFIXES openbabel3 include/openbabel3)
    find_library(OPENBABEL_LIBRARY NAMES openbabel openbabel-3)
    if(NOT OPENBABEL_INCLUDE_DIR OR NOT OPENBABEL_LIBRARY)
        message(FATAL_ERROR "WITH_OPENBABEL=ON but OpenBabel 3 was not found "
                            "(set OPENBABEL_INCLUDE_DIR / OPENBABEL_LIBRARY)")
    endif()
    message(STATUS "OpenBabel: ${OPENBABEL_LIBRARY} (${OPENBABEL_INCLUDE_DIR})")

    add_library(qxtal_io
        src/io/MoleculeLoader.h
        src/io/MoleculeLoader.cpp
    )
    target_include_directories(qxtal_io PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/io)
    target_include_directories(qxtal_io SYSTEM PRIVATE ${OPENBABEL_INCLUDE_DIR})
    target_link_libraries(qxtal_io PUBLIC qxtal_core PRIVATE ${OPENBABEL_LIBRARY})

    add_subdirectory(examples/mainwindow)
else()
    message(STATUS "WITH_OPENBABEL=OFF: src/io and examples/mainwindow are not built")
endif()
