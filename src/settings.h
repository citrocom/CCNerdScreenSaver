// SPDX-License-Identifier: GPL-3.0-or-later
// CCNerdScreenSaver - Copyright (c) 2026 Markus Debus, CITRO Computer
// See LICENSE and NOTICE for details.
#pragma once

#include "common.h"

struct Theme {
    const wchar_t* name;
    uint32_t bg, term, text, accent, dim;
    bool rainbow;   // colors cycle through the hue circle
    bool secret;    // only listed after the Konami code was entered
};

enum ThemeId {
    THEME_GREEN = 0, THEME_AMBER, THEME_ICE, THEME_BLUESCREEN, THEME_C64, THEME_NEON, THEME_PAPER,
    THEME_RGB, THEME_CUSTOM, THEME_PARTY,
    THEME_RANDOM,   // picks one of the themes above at every start (appended to keep saved values valid)
    THEME_COUNT
};

extern const Theme g_themes[THEME_COUNT];

enum BackgroundId { BG_NONE = 0, BG_STARFIELD, BG_HEXDUMP, BG_RETROGRID, BG_NETWORK, BG_RANDOM, BG_COUNT };
enum ClockId { CLOCK_OFF = 0, CLOCK_NORMAL, CLOCK_HEX, CLOCK_BINARY, CLOCK_UNIX, CLOCK_COUNT };
enum MonitorModeId { MON_ALL = 0, MON_PRIMARY, MON_SPECIFIC };

// Easter eggs that can be switched on and off individually (bit mask, stored as "EasterEggMask").
enum EggBit : uint32_t {
    EGGBIT_BSOD = 1u << 0,    // blue screen parody
    EGGBIT_GURU = 1u << 1,    // Guru Meditation
    EGGBIT_LOGO = 1u << 2,    // bouncing CC logo
    EGGBIT_DUCK = 1u << 3,    // rubber duck
    EGGBIT_RAM = 1u << 4,     // downloading more RAM
    EGGBIT_TERMS = 1u << 5,   // special effects of certain terms (418, 404, <blink>, ...)
    EGGBIT_DAYS = 1u << 6,    // special days
    EGGBIT_HEX = 1u << 7,     // hidden words in the hex dump
    EGGBIT_ALL = 0xFFu,
};

struct Palette {
    D2D1_COLOR_F bg, term, text, accent, dim;
};

struct Settings {
    int theme = THEME_GREEN;
    uint32_t customTerm = 0x33FF66, customText = 0xA8FFB8, customAccent = 0x00C040, customBack = 0x020802;
    std::wstring fontName = L"Consolas";
    int termSize = 5;          // 1..10
    int speed = 5;             // 1..10
    int displaySeconds = 8;    // 3..30
    int cardsPerScreen = 1;    // 1..3
    int background = BG_RANDOM;
    int clockMode = CLOCK_NORMAL;
    int monitorMode = MON_ALL;
    int monitorIndex = 0;      // used with MON_SPECIFIC
    bool scanlines = true;
    bool vignette = true;
    bool statusBar = true;
    bool glitch = true;
    bool easterEggs = true;
    uint32_t eggMask = EGGBIT_ALL;   // which easter eggs may appear (when easterEggs is on)
    bool EggOn(uint32_t bit) const { return easterEggs && (eggMask & bit) != 0; }
    bool sameOnAll = false;
    bool konami = false;       // secret theme unlocked
    std::wstring disabledGroups;   // ";id;id;" list of disabled topic groups
    std::wstring customTerms;      // content of the custom terms file
    std::wstring language;         // user interface language ("" = system language)

    bool IsGroupEnabled(const std::wstring& id) const;
    void SetGroupEnabled(const std::wstring& id, bool enabled);

    void Load(bool test = false);
    void Save(bool test = false) const;
    void SaveKonamiFlag() const;

    Palette GetPalette(double t) const;
    void ResolveRandomTheme();   // THEME_RANDOM -> a concrete theme for this run
};

std::wstring CustomTermsPath(bool test);
extern const wchar_t* const kDefaultCustomTerms;
