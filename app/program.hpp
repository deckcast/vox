// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 The DeckCast authors

#pragma once

/// @file
/// What is special in Vox. The frame of the program and its pages are in dc_venue_ui of core.

#include <deckcast/venue_ui/venue_program.hpp>

namespace dc::vox {

/// Gives the fixed data of Vox, without the About data.
[[nodiscard]] venue_ui::VenueProgramInfo program_info();

}  // namespace dc::vox
