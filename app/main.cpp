// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 The DeckCast authors

// deckcast-vox: the window program of DeckCast Vox. dc::app::Application reads the common options, such as --version
// and
// --dark. dc::venue_ui::VenueProgram reads "--port N".

#include <utility>

#include "about_info.hpp"
#include "program.hpp"

/// Runs Vox and gives the exit code.
int main(int argc, char** argv) {
    dc::venue_ui::VenueProgramInfo info = dc::vox::program_info();
    info.application.about = dc::vox::about_info;
    return dc::venue_ui::VenueProgram(std::move(info)).run(argc, argv);
}
