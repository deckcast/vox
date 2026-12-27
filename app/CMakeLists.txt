# SPDX-License-Identifier: GPL-3.0-or-later
# deckcast-vox: the window program.

add_library(vox_app STATIC program.cpp)
target_include_directories(vox_app PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(vox_app PUBLIC deckcast::venue_ui)
dc_set_warnings(vox_app)

add_executable(deckcast-vox WIN32 main.cpp)
target_link_libraries(deckcast-vox PRIVATE vox_app)
dc_set_warnings(deckcast-vox)
if(MSVC)
  # The WIN32 program starts at main(), as on the other systems.
  target_link_options(deckcast-vox PRIVATE /ENTRY:mainCRTStartup)
endif()

if(VOX_BUILD_TESTS)
  add_executable(vox_app_tests tests/program_test.cpp)
  target_link_libraries(vox_app_tests PRIVATE vox_app GTest::gtest_main)
  dc_set_warnings(vox_app_tests)
  gtest_discover_tests(vox_app_tests PROPERTIES LABELS unit)
endif()
