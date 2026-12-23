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

# A required dependency: the configuration stops.
function(simitar_missing what package)
    message(FATAL_ERROR
        "${what} not found. Install the Ubuntu/Debian package ${package} "
        "(all system packages: xargs -a apt-packages.txt sudo apt-get install -y).")
endfunction()

# An optional dependency of one traffic generator engine: the build goes on
# without that engine, and the configuration says so loudly.
set(SIMITAR_MISSING_ENGINES "")
function(simitar_optional_missing engine what package)
    message(WARNING
        "\n"
        "  ************************************************************\n"
        "  ${what} not found: the `${engine}` engine of simitar-gen\n"
        "  will NOT be built.\n"
        "  To build it, install the Ubuntu/Debian package ${package}\n"
        "  and run cmake again.\n"
        "  ************************************************************\n")
    set(SIMITAR_MISSING_ENGINES "${SIMITAR_MISSING_ENGINES};${engine}" PARENT_SCOPE)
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

###############################################################################
# Optional dependencies: one per traffic generator engine
###############################################################################

# libtins: a library, used by the `tins` engine.
find_path(TINS_INCLUDE_DIR tins/tins.h)
find_library(TINS_LIBRARY tins)
if(TINS_INCLUDE_DIR AND TINS_LIBRARY)
    set(SIMITAR_HAVE_LIBTINS 1)
else()
    set(SIMITAR_HAVE_LIBTINS 0)
    simitar_optional_missing(tins "libtins" "libtins-dev")
endif()

# Iperf 2: a program, run by the `iperf` engine. The engine uses options of
# Iperf 2.0.9 or later (rates in packets per second, --bind ip:port); Iperf 3
# is a different program, with other options.
set(SIMITAR_IPERF_MIN_VERSION 2.0.9)
find_program(IPERF_EXECUTABLE iperf)
set(SIMITAR_HAVE_IPERF 0)
if(IPERF_EXECUTABLE)
    execute_process(COMMAND ${IPERF_EXECUTABLE} -v
        OUTPUT_VARIABLE _iperf_out ERROR_VARIABLE _iperf_out
        TIMEOUT 10)
    string(REGEX MATCH "iperf version ([0-9]+\\.[0-9]+\\.[0-9]+)" _ "${_iperf_out}")
    set(IPERF_VERSION "${CMAKE_MATCH_1}")
    if(IPERF_VERSION AND IPERF_VERSION VERSION_GREATER_EQUAL SIMITAR_IPERF_MIN_VERSION
            AND IPERF_VERSION VERSION_LESS 3)
        set(SIMITAR_HAVE_IPERF 1)
    else()
        simitar_optional_missing(iperf
            "Iperf 2 (>= ${SIMITAR_IPERF_MIN_VERSION}; found `${IPERF_EXECUTABLE}`, version '${IPERF_VERSION}')"
            "iperf")
    endif()
else()
    simitar_optional_missing(iperf "Iperf 2 (the program `iperf`)" "iperf")
endif()

# D-ITG: programs, run by the `ditg` engine.
find_program(ITGSEND_EXECUTABLE ITGSend)
find_program(ITGRECV_EXECUTABLE ITGRecv)
if(ITGSEND_EXECUTABLE AND ITGRECV_EXECUTABLE)
    set(SIMITAR_HAVE_DITG 1)
else()
    set(SIMITAR_HAVE_DITG 0)
    simitar_optional_missing(ditg "D-ITG (the programs `ITGSend` and `ITGRecv`)" "d-itg")
endif()

###############################################################################
# Header-only dependencies
###############################################################################

# plog and rapidxml: sources versioned in third_party/ (see its README.md).
set(SIMITAR_THIRD_PARTY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/third_party)
set(PLOG_INCLUDE_DIR ${SIMITAR_THIRD_PARTY_DIR}/plog-1.1.2-c92a162/include)
# included as "rapidxml-1.13/rapidxml.hpp": the version is part of the path
set(RAPIDXML_PARENT_DIR ${SIMITAR_THIRD_PARTY_DIR})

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
configure_file(libsimitar/utils/Engines.h.in
    ${CMAKE_BINARY_DIR}/generated/utils/Engines.h @ONLY)

file(GLOB_RECURSE SIMITAR_LIB_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/libsimitar/core/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/libsimitar/db/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/libsimitar/flows/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/libsimitar/statistics/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/libsimitar/utils/*.cpp)
# the engines whose dependency is missing are not built
if(NOT SIMITAR_HAVE_LIBTINS)
    list(REMOVE_ITEM SIMITAR_LIB_SOURCES
        ${CMAKE_CURRENT_SOURCE_DIR}/libsimitar/flows/TinsFlow.cpp)
endif()
if(NOT SIMITAR_HAVE_IPERF)
    list(REMOVE_ITEM SIMITAR_LIB_SOURCES
        ${CMAKE_CURRENT_SOURCE_DIR}/libsimitar/flows/IperfFlow.cpp)
endif()
if(NOT SIMITAR_HAVE_DITG)
    list(REMOVE_ITEM SIMITAR_LIB_SOURCES
        ${CMAKE_CURRENT_SOURCE_DIR}/libsimitar/flows/DitgFlow.cpp)
endif()

add_library(simitar STATIC ${SIMITAR_LIB_SOURCES})
target_include_directories(simitar PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/libsimitar
    ${CMAKE_BINARY_DIR}/generated)
target_include_directories(simitar SYSTEM PUBLIC
    ${PLOG_INCLUDE_DIR}
    ${RAPIDXML_PARENT_DIR}
    ${ARMADILLO_INCLUDE_DIRS})
target_link_libraries(simitar PUBLIC
    SQLite::SQLite3
    ${ARMADILLO_LIBRARIES}
    Threads::Threads)
if(SIMITAR_HAVE_LIBTINS)
    target_include_directories(simitar SYSTEM PUBLIC ${TINS_INCLUDE_DIR})
    target_link_libraries(simitar PUBLIC ${TINS_LIBRARY})
endif()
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

###############################################################################
# Summary
###############################################################################

set(_engines "dummy")
foreach(_e IN ITEMS tins iperf ditg)
    if(NOT _e IN_LIST SIMITAR_MISSING_ENGINES)
        string(APPEND _engines " ${_e}")
    endif()
endforeach()
message(STATUS "simitar-gen engines built: ${_engines}")
list(REMOVE_ITEM SIMITAR_MISSING_ENGINES "")
if(SIMITAR_MISSING_ENGINES)
    string(REPLACE ";" " " _missing "${SIMITAR_MISSING_ENGINES}")
    message(WARNING "simitar-gen engines NOT built (missing dependencies, see above): ${_missing}")
endif()
