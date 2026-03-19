cmake_minimum_required(VERSION 3.21)
project(MRE LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Python REQUIRED COMPONENTS Interpreter Development.Module)

execute_process(
    COMMAND ${Python_EXECUTABLE} -c
        "import sysconfig; print(sysconfig.get_path('purelib'))"
    OUTPUT_VARIABLE PYTHON_SITE_PACKAGES
    OUTPUT_STRIP_TRAILING_WHITESPACE
)
list(APPEND CMAKE_PREFIX_PATH
    "${PYTHON_SITE_PACKAGES}/shiboken6_generator/lib/cmake"
)

# Auto-detect Qt from repo-level Qt/ directory (installed by aqtinstall)
set(REPO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")
file(GLOB QT_INSTALL_DIRS "${REPO_ROOT}/Qt/*/macos" "${REPO_ROOT}/Qt/*/gcc_64")
foreach(dir ${QT_INSTALL_DIRS})
    list(APPEND CMAKE_PREFIX_PATH "${dir}")
endforeach()

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Svg)
find_package(Shiboken6Tools REQUIRED)

# Framework include path fix for macOS + aqtinstall
set(SHIBOKEN_EXTRA "")
if(APPLE)
    get_target_property(_qtcore_loc Qt6::Core LOCATION)
    get_filename_component(_qt_fw_dir "${_qtcore_loc}/../../.." ABSOLUTE)
    get_filename_component(_qt_lib_dir "${_qt_fw_dir}/.." ABSOLUTE)
    list(APPEND SHIBOKEN_EXTRA "--framework-include-paths=${_qt_lib_dir}")
endif()

# Use qlementine headers from the submodule
set(QLEMENTINE_INCLUDE "${REPO_ROOT}/qlementine/lib/include")

qt_add_library(mylib_static STATIC mylib.h mylib.cpp)
target_include_directories(mylib_static PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${QLEMENTINE_INCLUDE}
)
target_link_libraries(mylib_static PUBLIC Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Svg)

set(GENERATED_DIR "${CMAKE_CURRENT_BINARY_DIR}/MRE")
set(WRAPPER_SOURCES
    ${GENERATED_DIR}/mre_module_wrapper.cpp
    ${GENERATED_DIR}/oclero_qlementine_radiusesf_wrapper.cpp
)

shiboken_generator_create_binding(
    EXTENSION_TARGET MRE
    GENERATED_SOURCES ${WRAPPER_SOURCES}
    HEADERS ${CMAKE_CURRENT_SOURCE_DIR}/bindings.h
    TYPESYSTEM_FILE ${CMAKE_CURRENT_SOURCE_DIR}/bindings.xml
    LIBRARY_TARGET mylib_static
    QT_MODULES Core Gui Widgets Svg
    SHIBOKEN_EXTRA_OPTIONS -I${CMAKE_CURRENT_SOURCE_DIR} -I${QLEMENTINE_INCLUDE} ${SHIBOKEN_EXTRA}
    FORCE_LIMITED_API
)

target_include_directories(MRE PRIVATE ${GENERATED_DIR})
