# SIMITAR: SnIffing, ModellIng and TrAffic geneRation.
#
# Build (from this folder):
#   cmake -S . -B build
#   cmake --build build -j
# The executables go to build/bin. System packages: apt-packages.txt.

cmake_minimum_required(VERSION 3.18)
# downloaded archives get the extraction time as their timestamp
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

# The version is written only here; utils/Version.h is generated from it.
project(simitar
    VERSION 0.5.0.0
    DESCRIPTION "SIMITAR: sniffing, modelling and traffic generation"
    LANGUAGES CXX)
set(SIMITAR_VERSION_NAME "Eulemur sanfordi")

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type" FORCE)
endif()
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

option(SIMITAR_CDT_V2
    "Write and read the compact (v2) labels of the Compact Trace Descriptor" OFF)
option(SIMITAR_BUILD_TESTS "Build the unit and integration test programs" ON)

###############################################################################
# System dependencies (see apt-packages.txt)
###############################################################################

function(simitar_missing what package)
    message(FATAL_ERROR
        "${what} not found. Install the Ubuntu/Debian package ${package} "
        "(all system packages: xargs -a apt-packages.txt sudo apt-get install -y).")
endfunction()

find_package(Threads REQUIRED)

find_package(SQLite3)
if(NOT SQLite3_FOUND)
    simitar_missing("SQLite3" "libsqlite3-dev")
endif()

find_package(Armadillo)
if(NOT ARMADILLO_FOUND)
    simitar_missing("Armadillo" "libarmadillo-dev")
endif()

find_path(TINS_INCLUDE_DIR tins/tins.h)
find_library(TINS_LIBRARY tins)
if(NOT TINS_INCLUDE_DIR OR NOT TINS_LIBRARY)
    simitar_missing("libtins" "libtins-dev")
endif()

###############################################################################
# Header-only dependencies
###############################################################################

# plog and rapidxml: tarballs kept in deps/, extracted into the build folder.
set(SIMITAR_DEPS_DIR ${CMAKE_BINARY_DIR}/deps)
foreach(archive plog.tar.gz rapidxml-1.13.tar.gz)
    set(stamp ${SIMITAR_DEPS_DIR}/.${archive}.extracted)
    if(NOT EXISTS ${stamp})
        file(ARCHIVE_EXTRACT
            INPUT ${CMAKE_CURRENT_SOURCE_DIR}/deps/${archive}
            DESTINATION ${SIMITAR_DEPS_DIR})
        file(TOUCH ${stamp})
    endif()
endforeach()

# tclap: the system package (libtclap-dev) if present, otherwise downloaded.
find_path(TCLAP_INCLUDE_DIR tclap/CmdLine.h)
if(NOT TCLAP_INCLUDE_DIR)
    include(FetchContent)
    FetchContent_Declare(tclap
        URL https://github.com/mirror/tclap/archive/refs/tags/v1.2.5.tar.gz
        URL_HASH SHA256=7e87d13734076fa4f626f6144ce9a02717198b3f054341a6886e2107b048b235
        # headers only: no CMakeLists.txt in this folder, so nothing is built
        SOURCE_SUBDIR include)
    FetchContent_MakeAvailable(tclap)
    set(TCLAP_INCLUDE_DIR ${tclap_SOURCE_DIR}/include)
endif()

###############################################################################
# libsimitar
###############################################################################

configure_file(libsimitar/utils/Version.h.in
    ${CMAKE_BINARY_DIR}/generated/utils/Version.h @ONLY)

file(GLOB_RECURSE SIMITAR_LIB_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/libsimitar/core/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/libsimitar/db/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/libsimitar/flows/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/libsimitar/utils/*.cpp)

add_library(simitar STATIC ${SIMITAR_LIB_SOURCES})
target_include_directories(simitar PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/libsimitar
    ${CMAKE_BINARY_DIR}/generated)
target_include_directories(simitar SYSTEM PUBLIC
    ${SIMITAR_DEPS_DIR}
    ${ARMADILLO_INCLUDE_DIRS}
    ${TINS_INCLUDE_DIR})
target_link_libraries(simitar PUBLIC
    SQLite::SQLite3
    ${ARMADILLO_LIBRARIES}
    ${TINS_LIBRARY}
    Threads::Threads)
if(SIMITAR_CDT_V2)
    target_compile_definitions(simitar PUBLIC CDT_V2=1)
endif()

###############################################################################
# Applications
###############################################################################

add_executable(trace-analyzer trace-analyzer/src/Main.cpp)
add_executable(simitar-gen simitar-gen/src/simitar-app.cpp)
foreach(app trace-analyzer simitar-gen)
    target_include_directories(${app} SYSTEM PRIVATE ${TCLAP_INCLUDE_DIR})
    target_link_libraries(${app} PRIVATE simitar)
endforeach()

if(SIMITAR_BUILD_TESTS)
    add_executable(unity-tests tests/unity/unity-tests.cpp)
    add_executable(integration-tests tests/integration/integration-tests.cpp)
    target_link_libraries(unity-tests PRIVATE simitar)
    target_link_libraries(integration-tests PRIVATE simitar)
endif()
