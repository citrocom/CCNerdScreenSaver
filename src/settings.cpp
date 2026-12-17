// SPDX-License-Identifier: GPL-3.0-or-later
// CCNerdScreenSaver - Copyright (c) 2026 Markus Debus, CITRO Computer
// See LICENSE and NOTICE for details.

#include "settings.h"

#include <algorithm>

static const wchar_t* const kRegKey = L"Software\\CITRO Computer\\" APP_NAME;
static const wchar_t* const kRegKeyTest = L"Software\\CITRO Computer\\" APP_NAME L"\\Test";

//                 name                     bg        term      text      accent    dim       rainbow secret
const Theme g_themes[THEME_COUNT] = {
    { L"Phosphor Green",           0x020802, 0x33FF66, 0xA8FFB8, 0x00C040, 0x0E4A1A, false, false },
    { L"Amber Terminal",           0x0A0600, 0xFFB000, 0xFFD58A, 0xCC7A00, 0x4A3000, false, false },
    { L"Ice Blue",                 0x00060C, 0x5CE1FF, 0xBEEFFF, 0x1E90FF, 0x0A3A55, false, false },
    { L"Blue Screen",              0x001E6E, 0xFFFFFF, 0xD0DCFF, 0x7FB2FF, 0x1A3C8E, false, false },
    { L"Commodore 64",             0x352879, 0xA59BFF, 0xD0CBFF, 0x70E0F0, 0x4A3F9A, false, false },
    { L"Cyberpunk Neon",           0x0A0014, 0xFF2BD6, 0x7CF9FF, 0xFFE600, 0x3A0A4A, false, false },
    { L"Paper White",              0x080808, 0xF2F2F2, 0xBDBDBD, 0x8A8A8A, 0x2A2A2A, false, false },
    { L"RGB Gaming",               0x050505, 0xFF0000, 0xFFFFFF, 0x00FF00, 0x202020, true,  false },
    { L"Custom",                   0x000000, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0x333333, false, false },
    { L"Party Mode (secret)",      0x12001F, 0xFF66FF, 0xFFFFFF, 0x66FFFF, 0x3A1050, true,  true  },
    { L"Random",                   0x020802, 0x33FF66, 0xA8FFB8, 0x00C040, 0x0E4A1A, false, false },
};

const wchar_t* const kDefaultCustomTerms =
    L"# CCNerdScreenSaver - custom terms\r\n"
    L"#\r\n"
    L"# One term per line:\r\n"
    L"#   TERM | Explanation\r\n"
    L"#   TERM | Long form | Explanation\r\n"
    L"#\r\n"
    L"# Terms without a group go to the topic \"Custom terms\".\r\n"
    L"# Start your own topic with:  @group my-id | My topic name\r\n"
    L"# Use \\| for a literal pipe character. Lines starting with # are comments.\r\n"
    L"#\r\n"
    L"# Examples (remove the # to activate):\r\n"
    L"# BOFH | Bastard Operator From Hell | The sysadmin you do not want to meet.\r\n"
    L"# Coffee | Fuel that converts developers into code.\r\n";

std::wstring CustomTermsPath(bool test)
{
    return AppDataDir() + (test ? L"\\custom_terms_test.txt" : L"\\custom_terms.txt");
}

bool Settings::IsGroupEnabled(const std::wstring& id) const
{
    return disabledGroups.find(L";" + id + L";") == std::wstring::npos;
}

void Settings::SetGroupEnabled(const std::wstring& id, bool enabled)
{
    std::wstring token = L";" + id + L";";
    size_t pos = disabledGroups.find(token);
    if (enabled) {
        if (pos != std::wstring::npos) disabledGroups.erase(pos, token.size() - 1);
        if (disabledGroups == L";") disabledGroups.clear();
    } else if (pos == std::wstring::npos) {
        if (disabledGroups.empty()) disabledGroups = L";";
        disabledGroups += id + L";";
    }
}

static DWORD ReadDword(HKEY key, const wchar_t* name, DWORD def)
{
    DWORD value = 0, size = sizeof(value), type = 0;
    if (RegQueryValueExW(key, name, nullptr, &type, reinterpret_cast<BYTE*>(&value), &size) == ERROR_SUCCESS &&
        type == REG_DWORD)
        return value;
    return def;
}

static std::wstring ReadString(HKEY key, const wchar_t* name, const std::wstring& def)
{
    DWORD type = 0, size = 0;
    if (RegQueryValueExW(key, name, nullptr, &type, nullptr, &size) != ERROR_SUCCESS || type != REG_SZ)
        return def;
    std::wstring s(size / sizeof(wchar_t) + 1, L'\0');
    if (RegQueryValueExW(key, name, nullptr, &type, reinterpret_cast<BYTE*>(&s[0]), &size) != ERROR_SUCCESS)
        return def;
    s.resize(wcslen(s.c_str()));
    return s;
}

static void WriteDword(HKEY key, const wchar_t* name, DWORD value)
{
    RegSetValueExW(key, name, 0, REG_DWORD, reinterpret_cast<const BYTE*>(&value), sizeof(value));
}

static void WriteString(HKEY key, const wchar_t* name, const std::wstring& value)
{
    RegSetValueExW(key, name, 0, REG_SZ, reinterpret_cast<const BYTE*>(value.c_str()),
                   static_cast<DWORD>((value.size() + 1) * sizeof(wchar_t)));
}

template <class T> static T Clamp(T v, T lo, T hi) { return std::max(lo, std::min(hi, v)); }

void Settings::Load(bool test)
{
    *this = Settings();
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, test ? kRegKeyTest : kRegKey, 0, KEY_READ, &key) == ERROR_SUCCESS) {
        theme = Clamp<int>(static_cast<int>(ReadDword(key, L"Theme", theme)), 0, THEME_COUNT - 1);
        customTerm = ReadDword(key, L"CustomTermColor", customTerm) & 0xFFFFFF;
        customText = ReadDword(key, L"CustomTextColor", customText) & 0xFFFFFF;
        customAccent = ReadDword(key, L"CustomAccentColor", customAccent) & 0xFFFFFF;
        customBack = ReadDword(key, L"CustomBackColor", customBack) & 0xFFFFFF;
        fontName = ReadString(key, L"Font", fontName);
        termSize = Clamp<int>(static_cast<int>(ReadDword(key, L"TermSize", termSize)), 1, 10);
        speed = Clamp<int>(static_cast<int>(ReadDword(key, L"Speed", speed)), 1, 10);
        displaySeconds = Clamp<int>(static_cast<int>(ReadDword(key, L"DisplaySeconds", displaySeconds)), 3, 30);
        cardsPerScreen = Clamp<int>(static_cast<int>(ReadDword(key, L"TermsPerScreen", cardsPerScreen)), 1, 3);
        background = Clamp<int>(static_cast<int>(ReadDword(key, L"Background", background)), 0, BG_COUNT - 1);
        clockMode = Clamp<int>(static_cast<int>(ReadDword(key, L"Clock", clockMode)), 0, CLOCK_COUNT - 1);
        monitorMode = Clamp<int>(static_cast<int>(ReadDword(key, L"MonitorMode", monitorMode)), 0, 2);
        monitorIndex = Clamp<int>(static_cast<int>(ReadDword(key, L"MonitorIndex", monitorIndex)), 0, 31);
        scanlines = ReadDword(key, L"Scanlines", scanlines) != 0;
        vignette = ReadDword(key, L"Vignette", vignette) != 0;
        statusBar = ReadDword(key, L"StatusBar", statusBar) != 0;
        glitch = ReadDword(key, L"Glitch", glitch) != 0;
        easterEggs = ReadDword(key, L"EasterEggs", easterEggs) != 0;
        eggMask = ReadDword(key, L"EasterEggMask", eggMask) & EGGBIT_ALL;
        sameOnAll = ReadDword(key, L"SameOnAllMonitors", sameOnAll) != 0;
        disabledGroups = ReadString(key, L"DisabledTopics", disabledGroups);
        RegCloseKey(key);
    }
    // The interface language always lives in the main key (the test run has no dialog).
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kRegKey, 0, KEY_READ, &key) == ERROR_SUCCESS) {
        language = ReadString(key, L"Language", L"");
        RegCloseKey(key);
    }
    // The Konami flag always lives in the main key.
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kRegKey, 0, KEY_READ, &key) == ERROR_SUCCESS) {
        konami = ReadDword(key, L"Konami", 0) != 0;
        RegCloseKey(key);
    }
    if (fontName.empty()) fontName = L"Consolas";
    if (!ReadTextFile(CustomTermsPath(test), customTerms)) customTerms = kDefaultCustomTerms;
    if (theme == THEME_PARTY && !konami) theme = THEME_GREEN;
}

void Settings::Save(bool test) const
{
    HKEY key = nullptr;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, test ? kRegKeyTest : kRegKey, 0, nullptr, 0, KEY_WRITE, nullptr, &key,
                        nullptr) == ERROR_SUCCESS) {
        WriteDword(key, L"Theme", theme);
        WriteDword(key, L"CustomTermColor", customTerm);
        WriteDword(key, L"CustomTextColor", customText);
        WriteDword(key, L"CustomAccentColor", customAccent);
        WriteDword(key, L"CustomBackColor", customBack);
        WriteString(key, L"Font", fontName);
        WriteDword(key, L"TermSize", termSize);
        WriteDword(key, L"Speed", speed);
        WriteDword(key, L"DisplaySeconds", displaySeconds);
        WriteDword(key, L"TermsPerScreen", cardsPerScreen);
        WriteDword(key, L"Background", background);
        WriteDword(key, L"Clock", clockMode);
        WriteDword(key, L"MonitorMode", monitorMode);
        WriteDword(key, L"MonitorIndex", monitorIndex);
        WriteDword(key, L"Scanlines", scanlines);
        WriteDword(key, L"Vignette", vignette);
        WriteDword(key, L"StatusBar", statusBar);
        WriteDword(key, L"Glitch", glitch);
        WriteDword(key, L"EasterEggs", easterEggs);
        WriteDword(key, L"EasterEggMask", eggMask);
        WriteDword(key, L"SameOnAllMonitors", sameOnAll);
        WriteString(key, L"DisabledTopics", disabledGroups);
        if (!test) WriteString(key, L"Language", language);
        RegCloseKey(key);
    }
    WriteTextFile(CustomTermsPath(test), customTerms);
}

void Settings::SaveKonamiFlag() const
{
    HKEY key = nullptr;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, kRegKey, 0, nullptr, 0, KEY_WRITE, nullptr, &key, nullptr) ==
        ERROR_SUCCESS) {
        WriteDword(key, L"Konami", konami ? 1 : 0);
        RegCloseKey(key);
    }
}

void Settings::ResolveRandomTheme()
{
    if (theme != THEME_RANDOM) return;
    std::vector<int> pool;
    for (int i = 0; i < THEME_COUNT; ++i) {
        if (i == THEME_RANDOM || i == THEME_CUSTOM) continue;   // custom colors are a deliberate choice
        if (g_themes[i].secret && !konami) continue;
        pool.push_back(i);
    }
    theme = pool[RandInt(0, static_cast<int>(pool.size()) - 1)];
}

Palette Settings::GetPalette(double t) const
{
    Palette p;
    const Theme& th = g_themes[theme];
    if (theme == THEME_CUSTOM) {
        p.bg = ColorRGB(customBack);
        p.term = ColorRGB(customTerm);
        p.text = ColorRGB(customText);
        p.accent = ColorRGB(customAccent);
        p.dim = ColorLerp(p.bg, p.accent, 0.35f);
        return p;
    }
    p.bg = ColorRGB(th.bg);
    p.term = ColorRGB(th.term);
    p.text = ColorRGB(th.text);
    p.accent = ColorRGB(th.accent);
    p.dim = ColorRGB(th.dim);
    if (th.rainbow) {
        float speedFactor = theme == THEME_PARTY ? 0.25f : 0.06f;
        float h = static_cast<float>(std::fmod(t * speedFactor, 1.0));
        p.term = ColorHSV(h, 0.85f, 1.0f);
        p.accent = ColorHSV(h + 0.33f, 0.9f, 1.0f);
        p.dim = ColorHSV(h + 0.5f, 0.8f, 0.30f);
        p.text = ColorLerp(ColorHSV(h + 0.15f, 0.35f, 1.0f), D2D1::ColorF(1, 1, 1), 0.4f);
    }
    return p;
}
