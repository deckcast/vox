# The screens in the room

A screen is a TV or a projector with a small computer that runs [DeckCast Screen](https://github.com/deckcast/screen), for example a Raspberry Pi. Vox tells each screen what to show.

## Add a screen

1. Start Vox.
2. Start the screen. It must be in the same network. After some seconds it shows a code of 8 letters and digits.
3. In Vox, select **Add a screen**. Type the code and a name, for example "Bar screen".

The screen remembers Vox and needs no code at the next start. A new screen shows the video and the lyrics.

To replace a broken screen, add the new one with the name of the old one. It gets the same picture and layout.

If the screen shows no code, or Vox does not find the code:

- Look at the code again. It changes after 5 minutes.
- Permit Vox in the firewall of the computer. Vox uses TCP port 8650 and UDP port 5353.
- Some networks block the search. Then give the screen the address that the status bar of Vox shows, for example `BAR-PC:8650`.

## Select what a screen shows

Use the list below the picture of the screen. The picture is a sample: it shows the places, but it does not play the video.

| Choice | Contents |
| --- | --- |
| Video and lyrics | The video of the room and the lyrics, in one of four layouts |
| Lyrics only | The lyrics on the full screen, for the singer |
| Video only | The video of the room |
| Venue name | The name from the panel "For all the screens" |
| Black | Nothing |

When there is no content, for example no video, the screen shows the venue name.

**Change** also sets the layout of the video and the lyrics: a small window, a band at the bottom, or side by side. **Test the lyrics** plays a test song of one minute with no sound, so you can look at the layouts before the night.

| Button | Function |
| --- | --- |
| Show the same on all | Sets one choice for all the screens |
| Black on all, End black | Makes all the screens black for a time. The choices do not change |
| Show the names | Shows its name on each screen for 10 seconds |

## Send a message

1. Type the message, or select a ready text.
2. Select the screen and the time.
3. Select **Show the message**. The message covers the picture until its time is over. **Remove the message** ends it earlier.

## Set the video

In "For all the screens", type the address of a stream, for example `udp://239.1.1.1:5000`, or select a file. The screens copy a file one time, then they play it in a loop. The second video plays while the first one is lost.

## Files

Vox keeps the choices, the key and the certificate in the folder `deckcast-vox/screens` in the DeckCast data folder of the user:

| System | Folder |
| --- | --- |
| Windows | `%LOCALAPPDATA%\DeckCast` |
| macOS | `~/Library/Application Support/DeckCast` |
| Linux | `~/.local/share/deckcast` |

Do not give the file with the key to other persons. When you remove the folder, you must add all the screens again.

## Options

| Option | Function |
| --- | --- |
| `--port N` | Uses a different port for the screens. The default is 8650 |
| `--guest-port N` | Uses a different port for the [phones of the guests](guests.md). The default is 8660 |
| `--dark`, `--light` | Starts in this mode |
| `--version`, `--licenses` | Writes the version or the licences |
