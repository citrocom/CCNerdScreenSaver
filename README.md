# CCNerdScreenSaver

A Windows screen saver for people who know what **418** means.

CCNerdScreenSaver shows random IT and internet terms in big letters - HTTP status codes, protocols,
abbreviations, error messages, well-known ports, shell commands and nerd culture - each with a short
explanation below it. Terms are "decrypted" character by character, explanations are typed out like
on a terminal, and the whole thing glitches away before the next term appears.

![CCNerdScreenSaver](docs/screenshots/saver_retrogrid.png)

**957 built-in terms in 21 topics** - see [TERMS.md](TERMS.md) for the full list.

The settings dialog speaks 10 languages (see [Languages](#languages)); the terms on the screen are always
shown in English.

## Screenshots

| | |
|---|---|
| ![Hex dump background, Amber Terminal theme, two terms per screen](docs/screenshots/saver_hexdump.png) | ![Commodore 64 theme with starfield](docs/screenshots/saver_c64.png) |
| *Hex dump background, Amber Terminal theme, two terms, binary clock* | *Commodore 64 theme, starfield, topic "Commodore & Amiga"* |
| ![Network packets background, Ice Blue theme](docs/screenshots/saver_network.png) | ![Glitch transition and a visitor](docs/screenshots/saver_duck.png) |
| *Network packets background, Ice Blue theme, Unix time clock* | *Glitch transition - and a visitor* |

Settings (shown in English - the dialog follows the Windows display language):

![Settings dialog](docs/screenshots/settings.png)

![Custom terms editor](docs/screenshots/custom_terms.png)

<details>
<summary>One more screenshot (spoiler)</summary>

![Blue screen parody](docs/screenshots/saver_bsod.png)

</details>

## Features

- Big term, long form and explanation, typed in terminal style with a blinking cursor
- 21 topics that can be switched on and off individually:
  HTTP status codes, Networking, E-mail, Web & APIs, Security, Hardware, Operating systems & Windows,
  Programming, Cloud & virtualization, Data & storage, Errors & legends, Units & numbers,
  Well-known ports, Shell & commands, Nerd culture & slang, AI & machine learning, Gaming,
  Game consoles, Retro consoles, Retro computers, Commodore & Amiga
- **Custom terms**: add your own terms and even your own topics (see below)
- Color themes: Phosphor Green, Amber Terminal, Ice Blue, Blue Screen, Commodore 64, Cyberpunk Neon,
  Paper White, RGB Gaming (cycles through the rainbow, of course), Random (a different theme at every start)
  and Custom (four freely chosen colors)
- Background effects: Starfield, Hex dump (with hidden messages), Retro grid (synthwave sun),
  Network packets (with pings), None or Random
- CRT scanlines, vignette and glitch effects (each can be switched off)
- Status bar with `user@host` prompt, terms shown, uptime, coffee level, a Y2038 countdown and a clock
  (normal, hexadecimal, binary or Unix time)
- Speed, display time, term size and monospaced font adjustable
- 1 to 3 terms per screen at the same time
- Runs on all monitors, on the primary monitor only, or on one specific monitor;
  optionally the same term on all monitors
- Per-monitor DPI aware, works from 720p to 4K
- Preview in the Windows screen saver settings, **Test** button in the settings dialog
- Settings dialog in 10 languages with tooltips for every setting
- Easter eggs. Lots of them. See below (spoilers!)

## Installation

1. Unpack the ZIP file.
2. Right-click `install.cmd` and choose **Run as administrator**. It copies the matching
   `CCNerdScreenSaver.scr` (x64 or x86) to `%SystemRoot%\System32` and opens the screen saver settings.
3. Select **CCNerdScreenSaver** and click **Settings...**.

Alternatively: right-click `CCNerdScreenSaver.scr` and choose **Install**.

To uninstall, delete `%SystemRoot%\System32\CCNerdScreenSaver.scr`. Settings are stored in
`HKEY_CURRENT_USER\Software\CITRO Computer\CCNerdScreenSaver`, custom terms in
`%APPDATA%\CCNerdScreenSaver\custom_terms.txt`.

## Settings

| Setting | Description |
|---|---|
| Color theme | Predefined themes, **Random** (a different one at every start) or **Custom** with your own term, text, accent and background colors |
| Font (mono) | Any monospaced font installed on the system (default: Consolas) |
| Term size | Size of the big term (1-10) |
| Background | None, Starfield, Hex dump, Retro grid, Network packets or Random |
| Clock | Off, normal, hexadecimal, binary or Unix time in the status bar |
| CRT scanlines / Vignette / Status bar / Glitch effects | Switch the effects on or off |
| Speed | Typing, decoding and background speed (1-10; the label goes to 11) |
| Display time | How long a term stays on screen after it is completely typed (3-30 s) |
| Terms per screen | 1, 2 or 3 terms at the same time |
| Monitors | All monitors, primary monitor only, or one specific monitor |
| Same term on all monitors | All monitors show the same term at the same time |
| Topics | Switch topic groups on and off (**All** / **None**) |
| Custom terms... | Editor for your own terms, with import/export and export of the built-in list |
| Easter eggs | Highly recommended. **Choose...** switches individual easter eggs on and off |
| Language | Language of the settings dialog - automatic (Windows display language) or chosen manually |

**Test** starts the screen saver with the current (not yet saved) settings.

Every setting has a tooltip - just hover over it.

## Languages

The settings dialog is available in English, German, French, Spanish, Italian, Portuguese, Dutch, Polish,
Russian and Ukrainian. By default the Windows display language is used (English if it is not available);
the language can also be chosen in the settings. The terms and texts on the screen itself are always in
English.

Translations live in `lang/<code>.txt` (`key=value`, UTF-8) and are embedded into the `.scr` as resources.
To add a language:

1. Copy `lang/en.txt` to `lang/<code>.txt` (two-letter ISO 639-1 code, e.g. `sv`) and translate the values.
   Keep placeholders such as `%d` and `%s` in the same order.
2. Add a line `LANG_<CODE> RCDATA "../lang/<code>.txt"` to `src/CCNerdScreenSaver.rc`.
3. Run `python3 tools/check_lang.py` to check for missing keys and placeholders, then rebuild.

Missing keys fall back to English.

## Custom terms

Click **Custom terms...** in the settings. One term per line:

```
TERM | Explanation
TERM | Long form | Explanation
```

- Lines starting with `#` are comments.
- Terms without a group go to the topic **Custom terms**.
- Start your own topic with `@group my-id | My topic name` - all following terms belong to it.
  Your topics show up in the topic list and can be switched on and off like the built-in ones.
- Use `\|` for a literal pipe character.
- **Export built-in list...** saves all built-in terms in the same format - a good starting point.

Example:

```
@group office | Our office
PEBKAC | Problem Exists Between Keyboard And Chair | The user. It's always the user.
Coffee machine | The most critical system in the building. No SLA, but everybody notices downtime.
```

## Easter eggs

<details>
<summary>Spoilers - click to reveal</summary>

Random events (the first one after 1-3 minutes, then every 2-5 minutes; each one can be switched on and off
with **Choose...** next to the easter egg setting - the bouncing logo and the rubber duck are the rarest):

- **Blue screen parody** - "Your PC ran into a problem that it couldn't handle: too many acronyms."
  Stop code `TOO_MANY_ACRONYMS`, with a fake (non-decodable) QR code. Just kidding, your PC is fine.
- **Guru Meditation** - the legendary blinking red Amiga error box.
- **Bouncing CC logo** - bounces around like a certain DVD logo. If it ever hits a corner exactly:
  confetti!
- **Rubber duck debugging** - a rubber duck with nerd glasses waddles across the screen and gives advice.
- **Downloading more RAM...** - the progress bar gets stuck at 99 %. Estimated time remaining: 42 years.

Term specials:

- **418** - a little ASCII teapot appears next to the term.
- **404** - the term itself goes missing every now and then.
- **&lt;blink&gt;** blinks, **&lt;marquee&gt;** scrolls.
- **Segmentation fault**, **Kernel panic**, **BSOD**, **SIGSEGV**, **General protection fault** - the card shakes.

Special days (a "Today" card appears first and then every 15 terms):

| Date | Event |
|---|---|
| March 14 | Pi Day |
| April 1 | April Fools' Day (RFC 2324 was published on this day) |
| May 25 | Towel Day - don't panic |
| Day 256 of the year | Programmer's Day (day 0x100) |
| Last Friday in July | SysAdmin Day |
| October 31 | Halloween |
| Friday the 13th | No deployments today |
| December 24-26 | Christmas - with snow |
| December 31 / January 1 | New Year - with confetti |

Settings dialog:

- The color theme list contains a locked entry **??? (locked)**. It is unlocked with the **Konami code**
  (Up, Up, Down, Down, Left, Right, Left, Right, B, A), typed anywhere in the settings window.
  The secret theme is **Party Mode** - rainbow colors and confetti.
- The link **Need a hint?** below the topics reveals a little more with every click, up to the full code.
- The **Secret code** lights show the progress while typing: one light per correct key, a wrong key turns
  them all off. Once unlocked, they shine in gold.
- While the code is typed, its keys are caught, so sliders, lists and the focus do not change
  (only the very first key still reaches the control that has the focus).
- The unlock is stored immediately (registry value `Konami`); delete the value to lock the theme again.
- The speed slider goes to eleven.

Hex dump background: watch the ASCII column closely.

Command line cheat for testing: `CCNerdScreenSaver.scr /s /egg:<name>` forces an easter egg -
`bsod`, `guru`, `logo`, `duck`, `ram`, `xmas`, `newyear`, `progday`, `sysadmin`, `towel`, `pi`, `april`,
`halloween`, `friday13`.

</details>

## Command line

| Parameter | Meaning |
|---|---|
| `/s` | Run the screen saver full screen |
| `/c` or `/c:<hwnd>` | Show the settings dialog |
| `/p <hwnd>` | Preview inside the given window (used by Windows) |
| *(none)* | Show the settings dialog |
| `/test` | Use the settings of the **Test** button (combined with `/s`) |
| `/egg:<name>` | Force an easter egg (combined with `/s`), see above |

## Building

### Visual Studio / CMake (Windows)

```cmd
cmake -S . -B build -A x64
cmake --build build --config Release
```

Use `-A Win32` for a 32-bit build. The result is `build\Release\CCNerdScreenSaver.scr`.

### MinGW-w64 (Linux cross build)

```sh
./build_mingw.sh
```

Creates `bin/x64/CCNerdScreenSaver.scr` and `bin/x86/CCNerdScreenSaver.scr`
(statically linked, no DLLs required).

The term list `data/terms.txt` is embedded into the `.scr` as a resource. After changing it, rebuild and
run `python3 tools/make_terms_md.py` to update [TERMS.md](TERMS.md).

## Project structure

```
data/terms.txt              built-in terms (embedded as resource)
lang/*.txt                  user interface languages (embedded as resources)
src/main.cpp                command line handling (/s, /c, /p, /test, /egg)
src/saver.cpp               windows per monitor, preview, frame loop, exit handling, special days
src/nerd_view.cpp           Direct2D/DirectWrite rendering: cards, backgrounds, status bar, effects, easter eggs
src/terms.cpp               term parser and shuffled term picker
src/settings.cpp            settings (registry), color themes, custom terms file
src/config_dialog.cpp       settings dialog and custom terms editor (localized, tooltips)
src/lang.cpp                language loader and system language detection
src/util.cpp                helpers (colors, UTF-8, files)
src/CCNerdScreenSaver.rc    dialogs, version info, icon, manifest, term list, languages
tools/make_icon.py          generates the icon
tools/make_terms_md.py      generates TERMS.md
tools/check_lang.py         checks the language files against English
```

## License

Copyright (c) 2026 Markus Debus, CITRO Computer

Licensed under the GNU General Public License v3.0 or later (`GPL-3.0-or-later`) with an
additional attribution term according to section 7(b) - see [LICENSE](LICENSE) and [NOTICE](NOTICE).

All product names, trademarks and registered trademarks mentioned in the term list belong to their
respective owners. They are used only to explain the terms.
