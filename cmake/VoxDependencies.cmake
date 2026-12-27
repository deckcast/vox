# SPDX-License-Identifier: GPL-3.0-or-later
# Finds the test library of Vox. Core finds all other libraries.
# Core skips GoogleTest when its own tests are off, so Vox finds it here.
# With vcpkg it comes from vcpkg.json. With DC_FETCH_DEPS=ON, FetchContent downloads it.
include(FetchContent)

if(VOX_BUILD_TESTS AND NOT TARGET GTest::gtest_main)
  find_package(GTest 1.14 CONFIG QUIET)
  if(NOT GTest_FOUND)
    if(NOT DC_FETCH_DEPS)
      message(FATAL_ERROR "GoogleTest not found. Use a vcpkg preset, or set DC_FETCH_DEPS=ON.")
    endif()
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_Declare(googletest
      URL https://github.com/google/googletest/releases/download/v1.15.2/googletest-1.15.2.tar.gz
      URL_HASH SHA256=7b42b4d6ed48810c5362c265a17faebe90dc2373c885e5216439d37927f02926)
    FetchContent_MakeAvailable(googletest)
    if(NOT TARGET GTest::gtest_main)
      add_library(GTest::gtest_main ALIAS gtest_main)
    endif()
  endif()
endif()
