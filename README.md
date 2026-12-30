# Extreme Air Fight Revived

*[Leggi in italiano](README.it.md)*

[![Support me on Ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/xsauroxplayer)

![Over the sea, in the first level](docs/screenshot.png)

**Extreme Air Fight** (Dosch Design, 1998), the arcade shooter with aeroplanes flying over filmed 3D landscapes, now
runs on Windows 10 and 11 from a folder. The game is in English.

The game is made with the ActionPack engine by FRB Computersysteme: DirectDraw, DirectSound and Cinepak films. This
project gives it a new `ddraw.dll`, which draws with Direct3D 11 and keeps the game's files and settings in its own
folder. The game's executable stays unchanged; Windows loads the DLL beside it.

## Play

1. Download `ExtremeAirFight-Revived.zip` from the [Releases](../../releases) page and extract it.
2. Run `ExtremeAirFight\EAF.EXE`.

No installation, no CD, no administrator rights, and nothing is written to the registry or the Windows folder.
Settings, high scores and log stay in the game's folder.

| Control | Action |
| --- | --- |
| Mouse | aim |
| Left button | fire |
| Right button | smart bomb |
| Space | pause |
| Esc | skip the intro, back to the menu |
| Alt+Enter | full screen or window |

START GAME begins at the current level, RESTART always at the first. The words for LEVEL-CODE are `sun`,
`canyon`, `winter`, `white` and `hover`, for levels 1 to 5: type one, then choose START GAME.

## What it fixes

- **Settings and scores.** The game kept them in the registry and in the Windows folder, where a normal user may not
  write. They are now in the game's folder.
- **Start-up.** The game copied itself to the Windows folder and ran from there; now it stays where it is.
- **Full screen.** A borderless window over the monitor, without changing the screen mode. The picture keeps its 4:3
  shape, with sharp pixels. It can also run in a window.
- **Films safe.** The game's "turbo mode" copied each film and deleted it afterwards; when the copy failed it deleted
  the original. It is always off.
- **Switching windows.** While another program is in front the game waits, its clock included.
- **Closing.** Closing the window during a menu, a film or a level left the program running without a window. Now it
  ends.
- **Menu.** The click or key that skips the intro no longer presses a menu button too.

The disc holds five levels, though the game's files describe twelve.

## Settings

`ExtremeAirFightRevived.ini`, beside the game (open it with Notepad):

| Section | Key | Values (default first) | Effect |
| --- | --- | --- | --- |
| `[display]` | `mode` | `fullscreen`, `window` | fullscreen is a borderless window over the monitor |
| `[display]` | `filter` | `sharp`, `smooth`, `nearest` | crisp even pixels, softer, plain doubling |
| `[display]` | `integer_scale` | `0`, `1` | 1 = only whole multiples of 640x480 |
| `[display]` | `renderer` | `gpu`, `gdi` | Direct3D 11, or GDI if that gives trouble |
| `[mouse]` | `capture` | `1`, `0` | in full screen the pointer stays inside the picture |
| `[debug]` | `log` | `1`, `0`, `2` | `ddraw_log.txt`: 1 start-up and problems, 0 nothing, 2 everything |

The section `[game]` holds the game's own settings, written by its OPTIONS screen.

## Building

You need Python 3 (with `pillow`, `capstone` and `pefile` only for the test and analysis tools), 7-Zip and Visual
Studio 2022 with C++. The game is not in this repository: `tools\build.py` reads the original CD, as an `.iso` image
or a folder.

```
pwsh -File tools/make_dist.ps1 -Disc "path\to\ExtremeAirFight.iso"
```

It runs `build.bat` (the DLL) and `tools\build.py` (the game folder), then writes `dist\ExtremeAirFight\` and
`dist\ExtremeAirFight-Revived.zip`. For development, run `build.bat`, then `python tools\build.py` (with the image in
`iso\`) to make `game\`; after that `build.bat` alone also puts the new DLL there.

| Path | Content |
| --- | --- |
| `wrapper\src\` | the sources of `ddraw.dll` (C): `ddraw.c` / `surface.c` DirectDraw, `present.c` window, mouse and drawing, `sound.c` DirectSound, `files.c` and `registry.c` files and settings, `input.c` scripted input for tests, `dd_main.c` hooks |
| `wrapper\ExtremeAirFightRevived.ini` | the default settings |
| `tools\` | `build.py`, `make_dist.ps1`, `run_test.sh` with `deskrun.c` (automatic tests), scripts for disassembly and Ghidra |
| `NOTES.md` | how the game and the port work, and the findings behind each fix |

## Testing

`tools/run_test.sh` (Git Bash) runs the game on a hidden desktop, muted, sends it clicks and keys at given seconds and
saves its frames. From the start into the first level:

```
bash tools/run_test.sh first 50 2 "5:320,196 14:200,200 18:330,240" "2:Esc"
```

All five levels, the end film, game over, the high scores and the options have been run this way. The joystick has not
been tried.

## License

The code in this repository is under the [MIT license](LICENSE). Extreme Air Fight and its data belong to their
rights holders.

## Support

This project is free. If you find it useful, you can [buy me a coffee on Ko-fi](https://ko-fi.com/xsauroxplayer).
