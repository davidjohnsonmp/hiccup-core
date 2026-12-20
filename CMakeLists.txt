# hiccup-core: shared code for Hiccup Audio plug-ins
# SPDX-License-Identifier: AGPL-3.0-or-later
#
# A plug-in pulls this in with FetchContent, pinned to a tag:
#
#   FetchContent_Declare(hiccup_core
#       GIT_REPOSITORY https://github.com/davidjohnsonmp/hiccup-core.git
#       GIT_TAG v1.0.0
#       GIT_SHALLOW TRUE)
#   FetchContent_MakeAvailable(hiccup_core)
#
# and gets:
#   hiccup::core            <hiccup/Fft.h> and <hiccup/WavFile.h>
#   hiccup_add_fonts(...)   the Josefin-based Face typeface as JUCE binary data
#   packaging/macos/        the installer script (found through the build folder)
#
# To work on hiccup-core and a plug-in together, configure the plug-in with
# -DFETCHCONTENT_SOURCE_DIR_HICCUP_CORE=/path/to/hiccup-core.
cmake_minimum_required(VERSION 3.22)

project(HiccupCore VERSION 1.0.0 LANGUAGES CXX)

add_library(hiccup_core INTERFACE)
add_library(hiccup::core ALIAS hiccup_core)
target_include_directories(hiccup_core INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(hiccup_core INTERFACE cxx_std_17)

set(HICCUP_CORE_DIR "${CMAKE_CURRENT_SOURCE_DIR}" CACHE INTERNAL "Where hiccup-core is")

# The plug-in's packaging/macos/build_pkg.sh reads this to find the shared
# installer script, wherever FetchContent put hiccup-core.
file(WRITE "${CMAKE_BINARY_DIR}/hiccup-core-path.txt" "${CMAKE_CURRENT_SOURCE_DIR}")

# Adds the Face typeface (Regular and Bold) as a JUCE binary data target. The
# symbols are <NAMESPACE>::FaceRegular_ttf and <NAMESPACE>::FaceBold_ttf.
# Call it after JUCE is available.
function(hiccup_add_fonts target)
    cmake_parse_arguments(PARSE_ARGV 1 ARG "" "NAMESPACE" "")
    if(NOT ARG_NAMESPACE)
        message(FATAL_ERROR "hiccup_add_fonts needs NAMESPACE")
    endif()
    juce_add_binary_data(${target}
        NAMESPACE ${ARG_NAMESPACE}
        SOURCES
            "${HICCUP_CORE_DIR}/fonts/Face-Regular.ttf"
            "${HICCUP_CORE_DIR}/fonts/Face-Bold.ttf")
endfunction()

# hiccup-core's own tests, only when it is built on its own.
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    enable_testing()
    add_executable(hiccup_core_tests tests/core_tests.cpp)
    target_link_libraries(hiccup_core_tests PRIVATE hiccup::core)
    if(NOT MSVC)
        target_compile_options(hiccup_core_tests PRIVATE -Wall -Wextra -Wshadow)
    endif()
    add_test(NAME core COMMAND hiccup_core_tests "${CMAKE_CURRENT_BINARY_DIR}")
    add_test(NAME distribution
        COMMAND bash "${CMAKE_CURRENT_SOURCE_DIR}/tests/distribution_test.sh" "${CMAKE_CURRENT_SOURCE_DIR}")
endif()
