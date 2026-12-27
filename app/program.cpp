// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 The DeckCast authors
#include "program.hpp"

namespace dc::vox {

/// Floor uses 8651 and 8661 as its ports, so that the two programs can run on one computer.
venue_ui::VenueProgramInfo program_info() {
    using venue_screens::ScreenShow;
    return {.application = {.program = "deckcast-vox",
                            .title = "DeckCast Vox",
                            .product = ui::Product::vox,
                            .size = {1200, 860},
                            .min_size = {1000, 700},
                            .mode = ui::Mode::dark},
            .name = "Vox",
            .port = 8650,
            .shows = {ScreenShow::song, ScreenShow::lyrics, ScreenShow::video, ScreenShow::name, ScreenShow::black},
            .guest_port = 8660};
}

}  // namespace dc::vox
