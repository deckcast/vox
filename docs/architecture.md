# Architecture

Vox is small, because Floor and Vox share most of their code. The shared code is in DeckCast core.

| Part | Location | Function |
| --- | --- | --- |
| `vox_app` | `app/program.cpp` | The data that is special in Vox: the name, the port, and what a screen can show |
| `deckcast-vox` | `app/main.cpp` | The program |
| `dc_venue_ui` | `external/core` | The frame of the program (`VenueProgram`, `VenueWindow`) and the pages (`NightPage`, `GuestPage`, `ScreensPage`) |
| `dc_venue_screens` | `external/core` | The choices for the screens, the messages, and the server that the screens connect to |
| `dc_venue_web` | `external/core` | The web page for the phones of the guests |
| `dc_venue` | `external/core` | The plan of the night and the rules for the guests, in the database that Floor and Vox share |

A new page of Vox goes in a class that derives from `VenueWindow`. A page that Floor and Vox both need goes in `dc_venue_ui`.

## The connection to the screens

1. At the first start, Vox makes a key and a certificate for this computer.
2. It opens TCP port 8650 and tells the local network its name. Floor uses 8651, so the two programs can run on one computer.
3. A screen finds the program and shows a code. The code proves to the screen and to the program that the other side is correct.
4. The connection is encrypted. The screen keeps the key of the program and refuses a different one.

## The connection to the phones

The page for the phones is on a second port, 8660, with no certificate, because a phone shows a warning for the certificate of Vox. This port gives only the page for the guests. A message goes to the database, and the staff must approve it before a screen shows it.

The details are in `external/core/docs/modules/server.md` and `external/core/docs/modules/client.md`.
