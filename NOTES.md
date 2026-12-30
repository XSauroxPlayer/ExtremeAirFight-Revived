# Extreme Air Fight (1998): notes

Engine "ActionPack V2.00/2.50" by FRB Computersysteme, published by Dosch Design GmbH. Rail shooter over 15 fps
Cinepak films. Our `ddraw.dll` is loaded by the unchanged `EAF.EXE`; `tools/build.py` builds `game/` from the disc
image (SHA-256 8c2ab467f5445e8497583a8e271780aa88d461d62dc017c4385b07ace0b3b6e7).

## The program
- AVIFIL32 + MSVFW32 (Windows' own Cinepak codec), DirectDraw 1, DirectSound, winmm joystick. Window class
  `ActionPack V2.00` (WndProc 0x4147b0).
- Settings in the registry, scores in `C:\Windows\APPlayer`, files copied there: all redirected (`registry.c` to the ini
  `[game]`, `files.c` to the game folder: `EAH.DAT`). Volumes are attenuations: 0 = loudest.
- `ActionPack.GO` (cp1252 ini) describes everything. `[levels]`: max=5, order 6,1,2,3,4 -> Level06, 01, 02, 03, 04.PRJ.
  12 levels are described, only 5 are on the disc.
- Main menu `FUN_004102b0`. START begins at the current level index (0x430898), which a level code changes; RESTART
  always begins at level 1.
- Films with X in the name are 640x360 (640x480 and 640x400 modes, 16 bit), the others 320 wide (320x240, 320x200, 8 bit).

## Playing
- Mouse (or joystick): aim. Left button: fire. Right button: smart bomb. Space: pause. Esc: back to the menu / quit.
- Level codes (LEVEL-CODE, then START): sun, canyon, winter, white, hover = levels 1-5. The other seven
  (looping, fighter, dessert, dragon, virtual, robot, wantmore) belong to levels that are not on the disc: they show the
  end film.
- The game's own cheats, typed while flying: EAFRB (all), EALIFEUP, EASHIELDUP, EASMART, EAKILL (game over). In the exe
  they are `xx...`: the program replaces `xx` with the project's name at start-up.

## Flaws of the original, left alone
- Missing on the disc: `SpeechNewWeaponSelected.SOU`, `hit.SOU`, a sound without a name in OPTIONS.
- One broken frame in `CanyonX.AVI` (about 3.5 s from the start; ffmpeg decodes it the same way).
- In OPTIONS the text "VideoMode 640x480 16 B" is cut at the right.

## The DLL
- `present.c`: a key or button held when the screen changes does not count until released (`present_new_screen`): the
  original's intro skip also pressed a menu button. Pause in the background with stopped clocks, Sleep(1) on an empty queue.
- `TurboMode` is always 0.
- `sound.c`: the primary buffer has its own vtable, different from the secondary ones'. The first version saved the primary's
  functions and used them for every buffer: each Lock answered DSERR_PRIOLEVELNEEDED (0x88780046), the game threw the
  sound away without a message and was silent. The primary buffer is now left alone. The muted tests had not noticed:
  after a change to the sound, run with `LOG=3` and check that the log has `Play` lines and no failed `Lock`.
- Closing the window (X, Alt+F4): only the game's main loop obeys WM_QUIT; the loops of menus, films and levels threw it away and
  the program stayed on without a window, holding the level's film. `obey_quit` in `present.c` ends the program there
  (the game has already saved its settings in WM_DESTROY). QUIT in the menu goes the original way.
- A film is opened by the game for itself alone: while the user plays a level, a test cannot open the same film.

## Tests (hidden desktop, muted, low integrity): `tools/run_test.sh`, see its header
Build with `./build.bat` (`cmd //c build.bat` from Git Bash silently does nothing). Menu in 640x480: START 320,196, RESTART 326,230,
OPTIONS 326,268, LEVEL-CODE 326,304, HIGHSCORE 326,340, QUIT 326,376; `2:Esc` skips the intro. Sliders want a drag
(video mode `6:383,252>470,252`, music `6:529,141>440,141`, sound effects `6:529,180>400,180`). Passed on 2026-12-30: 5 levels, change of level, end film, game over, name in the scores, options, volumes
saved, modes 640x480x16, 320x240x8 (a level) and 320x200x8 (menu), pause, bombs, window, Alt+Enter, GDI, exit. Game files unchanged.
The sound was confirmed by ear on the same day. Not tested: joystick.
