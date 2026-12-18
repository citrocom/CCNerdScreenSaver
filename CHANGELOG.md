# Changelog

## 1.3.1 - 2026-12-18

- The monitor now goes into standby when the display timeout of the power plan expires: the screen saver
  swallowed the Windows request to switch the monitor off (SC_MONITORPOWER), so the monitor stayed on forever
- While the monitor is off, the screen saver pauses (no drawing) instead of rendering in the dark

## 1.3.0 - 2026-12-17

- Easter eggs can be chosen individually: new button "Choose..." next to the easter egg setting
  (blue screen parody, Guru Meditation, downloading more RAM, bouncing CC logo, rubber duck,
  term effects, special days, hidden words in the hex dump)
- The bouncing CC logo and the rubber duck appear less often; the blue screen parody,
  Guru Meditation and "downloading more RAM" more often

## 1.2.0 - 2026-12-16

- The secret color theme now appears as a locked entry "??? (locked)" in the theme list; selecting it
  explains how to unlock it
- New hint link in the settings: every click reveals a little more about the secret code
- New "Secret code" progress lights that show each correct key while the code is typed
- The keys of the secret code are caught while it is typed, so sliders, lists and the focus no longer change
- New term "May the 4th"; the OSI model explanation now mentions layer 8 (957 terms)
- New color theme "Random": picks a different theme at every start
- Calmer confetti in Party Mode (and on New Year's Eve): fewer, smaller bursts that flutter down slowly

## 1.1.0 - 2026-12-15

- Settings dialog in 10 languages: English, German, French, Spanish, Italian, Portuguese, Dutch, Polish,
  Russian and Ukrainian - selected automatically by the Windows display language or chosen manually
  (the texts of the screen saver itself stay English)
- Tooltips for all settings
- 5 new topics with 200 new terms: Gaming, Game consoles, Retro consoles, Retro computers,
  Commodore & Amiga (now 956 terms in 21 topics)
- Wider settings dialog for longer translations
- Custom terms editor no longer selects the whole text when it opens

## 1.0.0 - 2026-12-15

First release.

- 756 built-in IT and internet terms in 16 topics, each with long form and explanation
- Terms are decoded character by character, explanations typed out terminal style, glitch transitions
- Topics can be switched on and off; custom terms and custom topics with import/export
- Color themes (Phosphor Green, Amber Terminal, Ice Blue, Blue Screen, Commodore 64, Cyberpunk Neon,
  Paper White, RGB Gaming, Custom)
- Background effects: Starfield, Hex dump, Retro grid, Network packets, Random
- CRT scanlines, vignette, status bar with clock (normal, hex, binary, Unix time)
- Adjustable speed, display time, term size, monospaced font and 1-3 terms per screen
- Monitor selection: all monitors, primary only or one specific monitor; same term on all monitors optional
- Preview mode, Test button, per-monitor DPI awareness, software rendering fallback
- Easter eggs, special days and a secret theme
