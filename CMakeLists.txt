# SPDX-License-Identifier: GPL-3.0-or-later
# Top-level build file for DeckCast Vox.
cmake_minimum_required(VERSION 3.25)

project(deckcast-vox
  VERSION 0.1.0
  DESCRIPTION "DeckCast Vox: Karaoke program with singers, songs and screens"
  LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Core is a git submodule. Its own tests, benchmarks and examples are not built here: core's CI
# runs them. Its options are set as normal variables, which its option() calls keep (CMP0077).
if(NOT EXISTS "${PROJECT_SOURCE_DIR}/external/core/CMakeLists.txt")
  message(FATAL_ERROR "external/core is empty. Run: git submodule update --init --recursive")
endif()
# The shared presets of core set the default of this option (cmake/presets/app-presets.json).
include(external/core/cmake/AppOptions.cmake)
dc_app_option(VOX_BUILD_TESTS TESTS "Build the GoogleTest executables of Vox" ON)

set(DC_BUILD_TESTS OFF)
set(DC_BUILD_BENCHMARKS OFF)
set(DC_BUILD_EXAMPLES OFF)
set(DC_BUILD_UI ON)
# dc_venue_ui has the frame and the pages that Floor and Vox share. CMake adds the libraries that it needs.
set(DC_LIBRARIES "venue_ui")
# The screens connect to the web server of dc_server (Drogon).
set(DC_WITH_NET ON)
set(DC_WITH_SERVER ON)
add_subdirectory(external/core EXCLUDE_FROM_ALL)

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake" "${PROJECT_SOURCE_DIR}/external/core/cmake")
include(VoxDependencies)

if(VOX_BUILD_TESTS)
  enable_testing()
  include(GoogleTest)
endif()

add_subdirectory(app)

# The About data: the version, the repository, the licence text and the third-party components with their notices.
# See external/core/docs/about.md.
dc_add_about(deckcast-vox
  FUNCTION dc::vox::about_info
  PRODUCT "DeckCast Vox"
  VERSION ${PROJECT_VERSION}
  DESCRIPTION "Karaoke program with singers, songs and screens"
  REPOSITORY https://github.com/deckcast/vox
  LICENSE GPL-3.0-or-later
  LICENSE_FILE ${PROJECT_SOURCE_DIR}/LICENSE)
# The app icon in the program file, the app bundle and the Linux menu. See external/core/docs/app-icons.md.
dc_add_app_icon(deckcast-vox
  PRODUCT vox
  VERSION ${PROJECT_VERSION}
  COMMENT "Karaoke program with singers, songs and screens")
