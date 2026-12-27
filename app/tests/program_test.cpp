// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 The DeckCast authors
#include "program.hpp"

#include <deckcast/venue_screens/screen_service.hpp>

#include <gtest/gtest.h>

#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace dc::vox {
namespace {

/// The port must stay the same, because a person can type it on a screen.
TEST(Program, HasFixedData) {
    const auto info = program_info();
    EXPECT_EQ(info.port, 8650);
    EXPECT_EQ(info.application.program, "deckcast-vox");
    EXPECT_EQ(info.shows.front(), venue_screens::ScreenShow::song);
}

/// The window opens with the page of the screens, and its commands and menus have no fault.
TEST(Program, OpensTheWindow) {
    ui::Root root(ui::Theme::make(ui::Product::vox, ui::Mode::dark));
    const auto service = venue_screens::ScreenService::offline({});
    ASSERT_TRUE(service.ok()) << service.error().message;
    const venue_ui::VenueWindow window(root, [](const std::function<void()>& /*task*/) {}, program_info(),
                                       service.value().get(), {});
    EXPECT_EQ(window.problems(), std::vector<std::string>{});
    EXPECT_NE(window.screens_page(), nullptr);
}

}  // namespace
}  // namespace dc::vox
