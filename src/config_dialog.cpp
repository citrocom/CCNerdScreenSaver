// SPDX-License-Identifier: GPL-3.0-or-later
// CCNerdScreenSaver - Copyright (c) 2026 Markus Debus, CITRO Computer
// See LICENSE and NOTICE for details.
//
// Settings dialog and custom terms editor (localized, with tooltips).

#include "config_dialog.h"

#include <commctrl.h>
#include <commdlg.h>
#include <windowsx.h>

#include <algorithm>
#include <set>

#include "lang.h"
#include "settings.h"
#include "terms.h"

namespace {

const UINT WM_APP_KONAMI = WM_APP + 42;
const UINT WM_APP_KONAMI_PROGRESS = WM_APP + 43;
const int kHintLevels = 5;   // hint.0 ... hint.4

Settings g_s;
TermDb g_db;
std::vector<LangInfo> g_langs;
HWND g_dlg = nullptr;
HWND g_tipMain = nullptr;
HWND g_tipCustom = nullptr;
HHOOK g_hook = nullptr;
int g_konamiPos = 0;
int g_konamiLeds = 0;            // lit progress LEDs (0..10)
std::set<UINT> g_swallowed;      // keys whose key-down was swallowed (swallow repeat/up too)
int g_hintLevel = 0;
int g_lastTheme = THEME_GREEN;   // last selectable theme (to step back from the locked entry)
bool g_filling = false;
HFONT g_monoFont = nullptr;

const UINT kKonami[] = { VK_UP, VK_UP, VK_DOWN, VK_DOWN, VK_LEFT, VK_RIGHT, VK_LEFT, VK_RIGHT, 'B', 'A' };

const wchar_t* const kBackgroundKeys[BG_COUNT] = { L"bg.none", L"bg.starfield", L"bg.hexdump", L"bg.retrogrid",
                                                   L"bg.network", L"bg.random" };
const wchar_t* const kClockKeys[CLOCK_COUNT] = { L"clock.off", L"clock.normal", L"clock.hex", L"clock.binary",
                                                 L"clock.unix" };

struct TextItem { int id; const wchar_t* key; };

const TextItem kMainTexts[] = {
    { IDC_GRP_APPEARANCE, L"grp.appearance" }, { IDC_LBL_THEME, L"lbl.theme" },
    { IDC_COL_TERM, L"btn.col_term" },         { IDC_COL_TEXT, L"btn.col_text" },
    { IDC_COL_ACCENT, L"btn.col_accent" },     { IDC_COL_BACK, L"btn.col_back" },
    { IDC_LBL_FONT, L"lbl.font" },             { IDC_LBL_SIZE, L"lbl.size" },
    { IDC_LBL_BACKGROUND, L"lbl.background" }, { IDC_LBL_CLOCK, L"lbl.clock" },
    { IDC_SCANLINES, L"chk.scanlines" },       { IDC_VIGNETTE, L"chk.vignette" },
    { IDC_STATUSBAR, L"chk.statusbar" },       { IDC_GLITCH, L"chk.glitch" },
    { IDC_GRP_ANIMATION, L"grp.animation" },   { IDC_LBL_SPEED, L"lbl.speed" },
    { IDC_LBL_DISPLAY, L"lbl.display" },       { IDC_LBL_CARDS, L"lbl.cards" },
    { IDC_GRP_MONITORS, L"grp.monitors" },     { IDC_SAMEONALL, L"chk.sameonall" },
    { IDC_GRP_TOPICS, L"grp.topics" },         { IDC_ALL, L"btn.all" },
    { IDC_NONE, L"btn.none" },                 { IDC_CUSTOM, L"btn.custom" },
    { IDC_EGGS, L"chk.eggs" },                 { IDC_EGGS_SELECT, L"btn.eggs_select" },
    { IDC_LBL_LANGUAGE, L"lbl.language" },
    { IDC_ABOUT, L"btn.about" },
    { IDC_DEFAULTS, L"btn.defaults" },         { IDC_TEST, L"btn.test" },
    { IDOK, L"btn.ok" },                       { IDCANCEL, L"btn.cancel" },
};

const TextItem kMainTips[] = {
    { IDC_THEME, L"tip.theme" },           { IDC_COL_TERM, L"tip.col_term" },
    { IDC_COL_TEXT, L"tip.col_text" },     { IDC_COL_ACCENT, L"tip.col_accent" },
    { IDC_COL_BACK, L"tip.col_back" },     { IDC_FONT, L"tip.font" },
    { IDC_TERMSIZE, L"tip.size" },         { IDC_BACKGROUND, L"tip.background" },
    { IDC_CLOCK, L"tip.clock" },           { IDC_SCANLINES, L"tip.scanlines" },
    { IDC_VIGNETTE, L"tip.vignette" },     { IDC_STATUSBAR, L"tip.statusbar" },
    { IDC_GLITCH, L"tip.glitch" },         { IDC_SPEED, L"tip.speed" },
    { IDC_DISPLAY, L"tip.display" },       { IDC_CARDS, L"tip.cards" },
    { IDC_MONITOR, L"tip.monitor" },       { IDC_SAMEONALL, L"tip.sameonall" },
    { IDC_GROUPS, L"tip.groups" },         { IDC_ALL, L"tip.all" },
    { IDC_NONE, L"tip.none" },             { IDC_CUSTOM, L"tip.custom" },
    { IDC_EGGS, L"tip.eggs" },             { IDC_LANGUAGE, L"tip.language" },
    { IDC_ABOUT, L"tip.about" },           { IDC_DEFAULTS, L"tip.defaults" },
    { IDC_TEST, L"tip.test" },             { IDC_HINT, L"tip.hint" },
    { IDC_KONAMI_LEDS, L"tip.leds" },      { IDC_EGGS_SELECT, L"tip.eggs_select" },
};

// Easter egg selection dialog: checkbox -> bit
struct EggItem { int id; uint32_t bit; const wchar_t* key; };
const EggItem kEggItems[] = {
    { IDC_EGG_BSOD, EGGBIT_BSOD, L"eggs.bsod" },   { IDC_EGG_GURU, EGGBIT_GURU, L"eggs.guru" },
    { IDC_EGG_RAM, EGGBIT_RAM, L"eggs.ram" },      { IDC_EGG_LOGO, EGGBIT_LOGO, L"eggs.logo" },
    { IDC_EGG_DUCK, EGGBIT_DUCK, L"eggs.duck" },   { IDC_EGG_TERMS, EGGBIT_TERMS, L"eggs.terms" },
    { IDC_EGG_DAYS, EGGBIT_DAYS, L"eggs.days" },   { IDC_EGG_HEX, EGGBIT_HEX, L"eggs.hex" },
};

const TextItem kEggTexts[] = {
    { IDC_EGGS_INTRO, L"eggs.intro" },         { IDC_EGGS_GRP_RANDOM, L"eggs.grp_random" },
    { IDC_EGGS_GRP_MORE, L"eggs.grp_more" },   { IDC_EGGS_ALL, L"btn.all" },
    { IDC_EGGS_NONE, L"btn.none" },            { IDOK, L"btn.ok" },
    { IDCANCEL, L"btn.cancel" },
};

const TextItem kCustomTexts[] = {
    { IDC_CUSTOM_HELP, L"custom.help" },   { IDC_IMPORT, L"btn.import" },
    { IDC_EXPORT, L"btn.export" },         { IDC_EXPORT_BUILTIN, L"btn.export_builtin" },
    { IDOK, L"btn.ok" },                   { IDCANCEL, L"btn.cancel" },
};

const TextItem kCustomTips[] = {
    { IDC_CUSTOM_EDIT, L"tip.custom_edit" }, { IDC_IMPORT, L"tip.import" },
    { IDC_EXPORT, L"tip.export" },           { IDC_EXPORT_BUILTIN, L"tip.export_builtin" },
};

// Watches the keys typed in the settings dialog (thread-local hook) for the Konami code.
// Once a sequence is running (after the first correct key), the keys that continue it are swallowed, so
// the arrow keys do not move sliders, lists or the focus while the code is typed in.
LRESULT CALLBACK KeyHook(int code, WPARAM wp, LPARAM lp)
{
    if (code == HC_ACTION) {
        UINT vk = static_cast<UINT>(wp);
        bool up = (lp & 0x80000000) != 0, repeat = (lp & 0x40000000) != 0;
        if (up || repeat) {
            if (g_swallowed.count(vk)) {
                if (up) g_swallowed.erase(vk);
                return 1;
            }
        } else {
            int before = g_konamiPos;
            if (vk == kKonami[g_konamiPos]) ++g_konamiPos;
            else g_konamiPos = (vk == kKonami[0]) ? 1 : 0;
            bool done = g_konamiPos == static_cast<int>(_countof(kKonami));
            if (g_dlg && (g_konamiPos != before || done))
                PostMessageW(g_dlg, WM_APP_KONAMI_PROGRESS, static_cast<WPARAM>(g_konamiPos), 0);
            if (done) {
                g_konamiPos = 0;
                if (g_dlg) PostMessageW(g_dlg, WM_APP_KONAMI, 0, 0);
            }
            if (before >= 1 && (done || g_konamiPos > before)) {
                g_swallowed.insert(vk);
                return 1;
            }
        }
    }
    return CallNextHookEx(g_hook, code, wp, lp);
}

template <size_t N> void ApplyTexts(HWND dlg, const TextItem (&items)[N])
{
    for (const auto& it : items) SetDlgItemTextW(dlg, it.id, Tr(it.key).c_str());
}

// Creates a tooltip window for the given controls (the old one is destroyed).
template <size_t N> HWND CreateTips(HWND dlg, HWND old, const TextItem (&items)[N])
{
    if (old) DestroyWindow(old);
    HWND tip = CreateWindowExW(WS_EX_TOPMOST, TOOLTIPS_CLASSW, nullptr, WS_POPUP | TTS_ALWAYSTIP | TTS_NOPREFIX,
                               CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, dlg, nullptr,
                               GetModuleHandleW(nullptr), nullptr);
    if (!tip) return nullptr;
    SendMessageW(tip, TTM_SETMAXTIPWIDTH, 0, 360);
    SendMessageW(tip, TTM_SETDELAYTIME, TTDT_AUTOPOP, 20000);
    for (const auto& it : items) {
        HWND ctl = GetDlgItem(dlg, it.id);
        if (!ctl) continue;
        std::wstring text = Tr(it.key);
        std::vector<HWND> targets{ ctl };
        COMBOBOXINFO cbi{ sizeof(cbi) };
        if (GetComboBoxInfo(ctl, &cbi) && cbi.hwndItem && cbi.hwndItem != ctl) targets.push_back(cbi.hwndItem);
        for (HWND h : targets) {
            TOOLINFOW ti{};
            ti.cbSize = sizeof(ti);
            ti.uFlags = TTF_IDISHWND | TTF_SUBCLASS;
            ti.hwnd = dlg;
            ti.uId = reinterpret_cast<UINT_PTR>(h);
            ti.lpszText = const_cast<wchar_t*>(text.c_str());
            SendMessageW(tip, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&ti));
        }
    }
    return tip;
}

// ------------------------------------------------------------------------------------------------------------
// Custom terms dialog

std::wstring GetEditText(HWND dlg, int id)
{
    int len = GetWindowTextLengthW(GetDlgItem(dlg, id));
    std::wstring text(len + 1, L'\0');
    GetDlgItemTextW(dlg, id, &text[0], len + 1);
    text.resize(len);
    return text;
}

void UpdateCustomInfo(HWND dlg)
{
    TermDb tmp;
    ParseResult r = tmp.LoadCustom(GetEditText(dlg, IDC_CUSTOM_EDIT));
    int topics = static_cast<int>(std::count_if(tmp.groups.begin(), tmp.groups.end(),
                                                [](const TermGroup& g) { return g.count > 0; }));
    std::wstring info = Format(Tr(L"custom.info").c_str(), r.terms, topics);
    if (r.ignored) info += Format(Tr(L"custom.ignored").c_str(), r.ignored);
    SetDlgItemTextW(dlg, IDC_CUSTOM_INFO, info.c_str());
}

std::wstring ToCrLf(const std::wstring& s)
{
    std::wstring r;
    r.reserve(s.size() + 64);
    for (wchar_t c : s) {
        if (c == L'\r') continue;
        if (c == L'\n') r += L"\r\n";
        else r += c;
    }
    return r;
}

bool FileDialog(HWND owner, bool save, std::wstring& path, const wchar_t* defName)
{
    wchar_t buf[MAX_PATH] = {};
    if (defName) wcsncpy_s(buf, defName, _TRUNCATE);
    std::wstring filter = Tr(L"file.filter_txt") + std::wstring(1, L'\0') + L"*.txt" + std::wstring(1, L'\0') +
                          Tr(L"file.filter_all") + std::wstring(1, L'\0') + L"*.*" + std::wstring(2, L'\0');
    OPENFILENAMEW ofn{ sizeof(ofn) };
    ofn.hwndOwner = owner;
    ofn.lpstrFilter = filter.c_str();
    ofn.lpstrFile = buf;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrDefExt = L"txt";
    ofn.Flags = save ? (OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST) : (OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST);
    BOOL ok = save ? GetSaveFileNameW(&ofn) : GetOpenFileNameW(&ofn);
    if (ok) path = buf;
    return ok != FALSE;
}

INT_PTR CALLBACK CustomProc(HWND dlg, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_INITDIALOG: {
        auto* text = reinterpret_cast<std::wstring*>(lp);
        SetWindowLongPtrW(dlg, GWLP_USERDATA, lp);
        SetWindowTextW(dlg, Tr(L"custom.title").c_str());
        ApplyTexts(dlg, kCustomTexts);
        HWND edit = GetDlgItem(dlg, IDC_CUSTOM_EDIT);
        if (g_monoFont) SendMessageW(edit, WM_SETFONT, reinterpret_cast<WPARAM>(g_monoFont), TRUE);
        SendMessageW(edit, EM_SETLIMITTEXT, 4 * 1024 * 1024, 0);
        SetWindowTextW(edit, ToCrLf(*text).c_str());
        UpdateCustomInfo(dlg);
        g_tipCustom = CreateTips(dlg, nullptr, kCustomTips);
        SetFocus(edit);
        SendMessageW(edit, EM_SETSEL, 0, 0);   // no "select all" - one key press must not wipe the list
        return FALSE;                          // we set the focus ourselves
    }
    case WM_DESTROY:
        g_tipCustom = nullptr;   // destroyed together with its owner
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDC_CUSTOM_EDIT:
            if (HIWORD(wp) == EN_CHANGE) UpdateCustomInfo(dlg);
            return TRUE;
        case IDC_IMPORT: {
            std::wstring path, text;
            if (FileDialog(dlg, false, path, nullptr)) {
                if (ReadTextFile(path, text)) SetDlgItemTextW(dlg, IDC_CUSTOM_EDIT, ToCrLf(text).c_str());
                else MessageBoxW(dlg, Tr(L"msg.read_fail").c_str(), APP_NAME, MB_ICONWARNING);
            }
            return TRUE;
        }
        case IDC_EXPORT: {
            std::wstring path;
            if (FileDialog(dlg, true, path, L"custom_terms.txt") &&
                !WriteTextFile(path, GetEditText(dlg, IDC_CUSTOM_EDIT)))
                MessageBoxW(dlg, Tr(L"msg.write_fail").c_str(), APP_NAME, MB_ICONWARNING);
            return TRUE;
        }
        case IDC_EXPORT_BUILTIN: {
            std::wstring path;
            if (FileDialog(dlg, true, path, L"ccnerd_builtin_terms.txt") &&
                !WriteTextFile(path, TermDb::BuiltInText()))
                MessageBoxW(dlg, Tr(L"msg.write_fail").c_str(), APP_NAME, MB_ICONWARNING);
            return TRUE;
        }
        case IDOK: {
            auto* text = reinterpret_cast<std::wstring*>(GetWindowLongPtrW(dlg, GWLP_USERDATA));
            *text = GetEditText(dlg, IDC_CUSTOM_EDIT);
            EndDialog(dlg, IDOK);
            return TRUE;
        }
        case IDCANCEL:
            EndDialog(dlg, IDCANCEL);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// ------------------------------------------------------------------------------------------------------------
// Easter egg selection dialog

INT_PTR CALLBACK EggsProc(HWND dlg, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_INITDIALOG: {
        SetWindowLongPtrW(dlg, GWLP_USERDATA, lp);
        uint32_t mask = *reinterpret_cast<uint32_t*>(lp);
        SetWindowTextW(dlg, Tr(L"eggs.title").c_str());
        ApplyTexts(dlg, kEggTexts);
        for (const auto& e : kEggItems) {
            SetDlgItemTextW(dlg, e.id, Tr(e.key).c_str());
            CheckDlgButton(dlg, e.id, (mask & e.bit) ? BST_CHECKED : BST_UNCHECKED);
        }
        return TRUE;
    }
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDC_EGGS_ALL:
        case IDC_EGGS_NONE:
            for (const auto& e : kEggItems)
                CheckDlgButton(dlg, e.id, LOWORD(wp) == IDC_EGGS_ALL ? BST_CHECKED : BST_UNCHECKED);
            return TRUE;
        case IDOK: {
            uint32_t mask = 0;
            for (const auto& e : kEggItems)
                if (IsDlgButtonChecked(dlg, e.id) == BST_CHECKED) mask |= e.bit;
            *reinterpret_cast<uint32_t*>(GetWindowLongPtrW(dlg, GWLP_USERDATA)) = mask;
            EndDialog(dlg, IDOK);
            return TRUE;
        }
        case IDCANCEL:
            EndDialog(dlg, IDCANCEL);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// ------------------------------------------------------------------------------------------------------------
// Main settings dialog

void RebuildDb()
{
    g_db.Clear();
    g_db.LoadBuiltIn();
    g_db.LoadCustom(g_s.customTerms);
}

// Topic name for the dialog: built-in topics are translated, custom topics keep their own names.
std::wstring TopicName(const TermGroup& g)
{
    std::wstring key = L"topic." + g.id;
    if ((!g.custom || g.id == L"custom") && HasText(key.c_str())) return Tr(key);
    return g.name;
}

void UpdateTopicInfo(HWND dlg)
{
    HWND lv = GetDlgItem(dlg, IDC_GROUPS);
    int n = ListView_GetItemCount(lv), topics = 0, terms = 0, total = 0;
    for (int i = 0; i < n; ++i) {
        LVITEMW it{};
        it.mask = LVIF_PARAM;
        it.iItem = i;
        ListView_GetItem(lv, &it);
        int cnt = g_db.groups[it.lParam].count;
        total += cnt;
        if (ListView_GetCheckState(lv, i)) { ++topics; terms += cnt; }
    }
    SetDlgItemTextW(dlg, IDC_TOPICINFO, Format(Tr(L"topicinfo").c_str(), terms, total, topics).c_str());
}

void ReadGroupChecks(HWND dlg)
{
    HWND lv = GetDlgItem(dlg, IDC_GROUPS);
    int n = ListView_GetItemCount(lv);
    for (int i = 0; i < n; ++i) {
        LVITEMW it{};
        it.mask = LVIF_PARAM;
        it.iItem = i;
        ListView_GetItem(lv, &it);
        g_s.SetGroupEnabled(g_db.groups[it.lParam].id, ListView_GetCheckState(lv, i) != FALSE);
    }
}

void FillGroups(HWND dlg)
{
    g_filling = true;
    HWND lv = GetDlgItem(dlg, IDC_GROUPS);
    ListView_DeleteAllItems(lv);
    int row = 0;
    for (size_t i = 0; i < g_db.groups.size(); ++i) {
        const TermGroup& g = g_db.groups[i];
        if (g.custom && g.count == 0) continue;   // hide empty custom topics
        std::wstring label = TopicName(g) + Format(L"  (%d)", g.count);
        LVITEMW it{};
        it.mask = LVIF_TEXT | LVIF_PARAM;
        it.iItem = row;
        it.pszText = const_cast<wchar_t*>(label.c_str());
        it.lParam = static_cast<LPARAM>(i);
        ListView_InsertItem(lv, &it);
        ListView_SetCheckState(lv, row, g_s.IsGroupEnabled(g.id));
        ++row;
    }
    g_filling = false;
    UpdateTopicInfo(dlg);
}

std::wstring ThemeName(int i)
{
    if (i == THEME_CUSTOM) return Tr(L"theme.custom");
    if (i == THEME_PARTY) return Tr(g_s.konami ? L"theme.party" : L"theme.locked");
    if (i == THEME_RANDOM) return Tr(L"theme.random");
    return g_themes[i].name;
}

void FillThemes(HWND dlg)
{
    HWND cb = GetDlgItem(dlg, IDC_THEME);
    ComboBox_ResetContent(cb);
    // Display order: the fixed themes, "Random", "Custom", then the secret theme (locked "???" until the
    // Konami code was entered). The item data holds the theme id stored in the registry.
    const int order[THEME_COUNT] = { THEME_GREEN, THEME_AMBER, THEME_ICE, THEME_BLUESCREEN, THEME_C64, THEME_NEON,
                                     THEME_PAPER, THEME_RGB, THEME_RANDOM, THEME_CUSTOM, THEME_PARTY };
    for (int i : order) {
        int idx = ComboBox_AddString(cb, ThemeName(i).c_str());
        ComboBox_SetItemData(cb, idx, i);
        if (i == g_s.theme) ComboBox_SetCurSel(cb, idx);
    }
    g_lastTheme = g_s.theme;
}

void SelectThemeItem(HWND dlg, int theme)
{
    HWND cb = GetDlgItem(dlg, IDC_THEME);
    for (int i = 0; i < ComboBox_GetCount(cb); ++i)
        if (static_cast<int>(ComboBox_GetItemData(cb, i)) == theme) ComboBox_SetCurSel(cb, i);
}

void UpdateHint(HWND dlg)
{
    std::wstring key = g_s.konami ? L"hint.done" : Format(L"hint.%d", g_hintLevel);
    SetDlgItemTextW(dlg, IDC_HINT, Tr(key).c_str());
    InvalidateRect(GetDlgItem(dlg, IDC_KONAMI_LEDS), nullptr, TRUE);
}

// Progress LEDs of the secret code ("Blinkenlights"): one per correct key; all lit once unlocked.
void DrawLeds(const DRAWITEMSTRUCT* di)
{
    HDC dc = di->hDC;
    RECT r = di->rcItem;
    FillRect(dc, &r, GetSysColorBrush(COLOR_BTNFACE));
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, GetSysColor(COLOR_BTNTEXT));
    HFONT old = static_cast<HFONT>(SelectObject(dc, reinterpret_cast<HFONT>(SendMessageW(di->hwndItem, WM_GETFONT, 0, 0))));
    std::wstring label = Tr(L"leds.label");
    RECT tr = r;
    DrawTextW(dc, label.c_str(), -1, &tr, DT_SINGLELINE | DT_VCENTER | DT_LEFT | DT_NOPREFIX | DT_CALCRECT);
    tr.bottom = r.bottom;
    tr.top = r.top;
    DrawTextW(dc, label.c_str(), -1, &tr, DT_SINGLELINE | DT_VCENTER | DT_LEFT | DT_NOPREFIX);
    SelectObject(dc, old);

    int h = r.bottom - r.top;
    int d = std::max(6, h - 4);
    int gap = d / 2;
    int x = tr.right + d;
    int lit = g_s.konami ? static_cast<int>(_countof(kKonami)) : g_konamiLeds;
    HPEN pen = CreatePen(PS_SOLID, 1, RGB(40, 40, 40));
    HGDIOBJ oldPen = SelectObject(dc, pen);
    for (int i = 0; i < static_cast<int>(_countof(kKonami)); ++i) {
        bool on = i < lit;
        COLORREF c = on ? (g_s.konami ? RGB(255, 200, 40) : RGB(51, 230, 90)) : RGB(70, 70, 70);
        HBRUSH b = CreateSolidBrush(c);
        HGDIOBJ oldBrush = SelectObject(dc, b);
        int y = r.top + (h - d) / 2;
        Ellipse(dc, x, y, x + d, y + d);
        if (on) {   // little highlight, like a real LED
            HBRUSH hl = CreateSolidBrush(RGB(230, 255, 230));
            RECT hr = { x + d / 4, y + d / 5, x + d / 4 + std::max(1, d / 4), y + d / 5 + std::max(1, d / 4) };
            FillRect(dc, &hr, hl);
            DeleteObject(hl);
        }
        SelectObject(dc, oldBrush);
        DeleteObject(b);
        x += d + gap + (i % 2 == 1 ? gap : 0);   // pairs, like the code: up up, down down, ...
    }
    SelectObject(dc, oldPen);
    DeleteObject(pen);
}

int SelectedTheme(HWND dlg)
{
    HWND cb = GetDlgItem(dlg, IDC_THEME);
    int sel = ComboBox_GetCurSel(cb);
    return sel < 0 ? THEME_GREEN : static_cast<int>(ComboBox_GetItemData(cb, sel));
}

void UpdateColorButtons(HWND dlg)
{
    bool custom = SelectedTheme(dlg) == THEME_CUSTOM;
    for (int id : { IDC_COL_TERM, IDC_COL_TEXT, IDC_COL_ACCENT, IDC_COL_BACK }) {
        EnableWindow(GetDlgItem(dlg, id), custom);
        InvalidateRect(GetDlgItem(dlg, id), nullptr, TRUE);
    }
}

int CALLBACK EnumFontProc(const LOGFONTW* lf, const TEXTMETRICW*, DWORD, LPARAM lp)
{
    auto* names = reinterpret_cast<std::set<std::wstring>*>(lp);
    if ((lf->lfPitchAndFamily & 3) == FIXED_PITCH && lf->lfFaceName[0] != L'@') names->insert(lf->lfFaceName);
    return 1;
}

void FillFonts(HWND dlg)
{
    std::set<std::wstring> names;
    LOGFONTW lf{};
    lf.lfCharSet = DEFAULT_CHARSET;
    HDC dc = GetDC(dlg);
    EnumFontFamiliesExW(dc, &lf, reinterpret_cast<FONTENUMPROCW>(EnumFontProc), reinterpret_cast<LPARAM>(&names), 0);
    ReleaseDC(dlg, dc);
    names.insert(L"Consolas");
    HWND cb = GetDlgItem(dlg, IDC_FONT);
    ComboBox_ResetContent(cb);
    for (const auto& n : names) ComboBox_AddString(cb, n.c_str());
}

BOOL CALLBACK EnumMonProc(HMONITOR mon, HDC, LPRECT, LPARAM lp)
{
    auto* cb = reinterpret_cast<HWND>(lp);
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(mon, &mi);
    int n = ComboBox_GetCount(cb) - 1;
    bool primary = (mi.dwFlags & MONITORINFOF_PRIMARY) != 0;
    std::wstring label = Format(Tr(primary ? L"mon.item_primary" : L"mon.item").c_str(), n,
                                mi.rcMonitor.right - mi.rcMonitor.left, mi.rcMonitor.bottom - mi.rcMonitor.top);
    ComboBox_AddString(cb, label.c_str());
    return TRUE;
}

void FillLocalizedCombos(HWND dlg)
{
    HWND bg = GetDlgItem(dlg, IDC_BACKGROUND);
    ComboBox_ResetContent(bg);
    for (auto k : kBackgroundKeys) ComboBox_AddString(bg, Tr(k).c_str());
    HWND clock = GetDlgItem(dlg, IDC_CLOCK);
    ComboBox_ResetContent(clock);
    for (auto k : kClockKeys) ComboBox_AddString(clock, Tr(k).c_str());
    HWND cards = GetDlgItem(dlg, IDC_CARDS);
    ComboBox_ResetContent(cards);
    for (auto c : { L"1", L"2", L"3" }) ComboBox_AddString(cards, c);
    HWND mon = GetDlgItem(dlg, IDC_MONITOR);
    ComboBox_ResetContent(mon);
    ComboBox_AddString(mon, Tr(L"mon.all").c_str());
    ComboBox_AddString(mon, Tr(L"mon.primary").c_str());
    EnumDisplayMonitors(nullptr, nullptr, EnumMonProc, reinterpret_cast<LPARAM>(mon));

    HWND lang = GetDlgItem(dlg, IDC_LANGUAGE);
    ComboBox_ResetContent(lang);
    ComboBox_SetItemData(lang, ComboBox_AddString(lang, Tr(L"lang.auto").c_str()), -1);
    int sel = 0;
    for (size_t i = 0; i < g_langs.size(); ++i) {
        int idx = ComboBox_AddString(lang, g_langs[i].name.c_str());
        ComboBox_SetItemData(lang, idx, static_cast<LPARAM>(i));
        if (_wcsicmp(g_langs[i].code.c_str(), g_s.language.c_str()) == 0) sel = idx;
    }
    ComboBox_SetCurSel(lang, sel);
}

void UpdateTrackLabels(HWND dlg)
{
    int size = static_cast<int>(SendDlgItemMessageW(dlg, IDC_TERMSIZE, TBM_GETPOS, 0, 0));
    int speed = static_cast<int>(SendDlgItemMessageW(dlg, IDC_SPEED, TBM_GETPOS, 0, 0));
    int disp = static_cast<int>(SendDlgItemMessageW(dlg, IDC_DISPLAY, TBM_GETPOS, 0, 0));
    SetDlgItemTextW(dlg, IDC_TERMSIZE_VAL, Format(L"%d", size).c_str());
    SetDlgItemTextW(dlg, IDC_SPEED_VAL, speed == 10 ? L"11" : Format(L"%d", speed).c_str());   // goes to eleven
    SetDlgItemTextW(dlg, IDC_DISPLAY_VAL, Format(Tr(L"display.seconds").c_str(), disp).c_str());
}

void LoadControls(HWND dlg)
{
    FillThemes(dlg);
    SetDlgItemTextW(dlg, IDC_FONT, g_s.fontName.c_str());
    SendDlgItemMessageW(dlg, IDC_TERMSIZE, TBM_SETPOS, TRUE, g_s.termSize);
    SendDlgItemMessageW(dlg, IDC_SPEED, TBM_SETPOS, TRUE, g_s.speed);
    SendDlgItemMessageW(dlg, IDC_DISPLAY, TBM_SETPOS, TRUE, g_s.displaySeconds);
    ComboBox_SetCurSel(GetDlgItem(dlg, IDC_BACKGROUND), g_s.background);
    ComboBox_SetCurSel(GetDlgItem(dlg, IDC_CLOCK), g_s.clockMode);
    ComboBox_SetCurSel(GetDlgItem(dlg, IDC_CARDS), g_s.cardsPerScreen - 1);
    HWND mon = GetDlgItem(dlg, IDC_MONITOR);
    int monSel = g_s.monitorMode == MON_SPECIFIC ? 2 + g_s.monitorIndex : g_s.monitorMode;
    if (monSel >= ComboBox_GetCount(mon)) monSel = 0;
    ComboBox_SetCurSel(mon, monSel);
    CheckDlgButton(dlg, IDC_SCANLINES, g_s.scanlines ? BST_CHECKED : BST_UNCHECKED);
    CheckDlgButton(dlg, IDC_VIGNETTE, g_s.vignette ? BST_CHECKED : BST_UNCHECKED);
    CheckDlgButton(dlg, IDC_STATUSBAR, g_s.statusBar ? BST_CHECKED : BST_UNCHECKED);
    CheckDlgButton(dlg, IDC_GLITCH, g_s.glitch ? BST_CHECKED : BST_UNCHECKED);
    CheckDlgButton(dlg, IDC_EGGS, g_s.easterEggs ? BST_CHECKED : BST_UNCHECKED);
    EnableWindow(GetDlgItem(dlg, IDC_EGGS_SELECT), g_s.easterEggs);
    CheckDlgButton(dlg, IDC_SAMEONALL, g_s.sameOnAll ? BST_CHECKED : BST_UNCHECKED);
    FillGroups(dlg);
    UpdateColorButtons(dlg);
    UpdateTrackLabels(dlg);
}

void ReadControls(HWND dlg)
{
    g_s.theme = SelectedTheme(dlg);
    wchar_t font[LF_FACESIZE] = {};
    GetDlgItemTextW(dlg, IDC_FONT, font, LF_FACESIZE);
    g_s.fontName = Trim(font);
    if (g_s.fontName.empty()) g_s.fontName = L"Consolas";
    g_s.termSize = static_cast<int>(SendDlgItemMessageW(dlg, IDC_TERMSIZE, TBM_GETPOS, 0, 0));
    g_s.speed = static_cast<int>(SendDlgItemMessageW(dlg, IDC_SPEED, TBM_GETPOS, 0, 0));
    g_s.displaySeconds = static_cast<int>(SendDlgItemMessageW(dlg, IDC_DISPLAY, TBM_GETPOS, 0, 0));
    g_s.background = std::max(0, ComboBox_GetCurSel(GetDlgItem(dlg, IDC_BACKGROUND)));
    g_s.clockMode = std::max(0, ComboBox_GetCurSel(GetDlgItem(dlg, IDC_CLOCK)));
    g_s.cardsPerScreen = std::max(0, ComboBox_GetCurSel(GetDlgItem(dlg, IDC_CARDS))) + 1;
    int mon = std::max(0, ComboBox_GetCurSel(GetDlgItem(dlg, IDC_MONITOR)));
    if (mon < 2) {
        g_s.monitorMode = mon;
        g_s.monitorIndex = 0;
    } else {
        g_s.monitorMode = MON_SPECIFIC;
        g_s.monitorIndex = mon - 2;
    }
    g_s.scanlines = IsDlgButtonChecked(dlg, IDC_SCANLINES) == BST_CHECKED;
    g_s.vignette = IsDlgButtonChecked(dlg, IDC_VIGNETTE) == BST_CHECKED;
    g_s.statusBar = IsDlgButtonChecked(dlg, IDC_STATUSBAR) == BST_CHECKED;
    g_s.glitch = IsDlgButtonChecked(dlg, IDC_GLITCH) == BST_CHECKED;
    g_s.easterEggs = IsDlgButtonChecked(dlg, IDC_EGGS) == BST_CHECKED;
    g_s.sameOnAll = IsDlgButtonChecked(dlg, IDC_SAMEONALL) == BST_CHECKED;
    HWND lang = GetDlgItem(dlg, IDC_LANGUAGE);
    int li = static_cast<int>(ComboBox_GetItemData(lang, ComboBox_GetCurSel(lang)));
    g_s.language = (li >= 0 && li < static_cast<int>(g_langs.size())) ? g_langs[li].code : L"";
    ReadGroupChecks(dlg);
}

// Sets all texts of the dialog in the current language and reloads the controls from g_s.
void ApplyLanguage(HWND dlg)
{
    SetWindowTextW(dlg, Format(Tr(L"title").c_str(), VER_STRING_W).c_str());
    ApplyTexts(dlg, kMainTexts);
    FillLocalizedCombos(dlg);
    LoadControls(dlg);
    UpdateHint(dlg);
    g_tipMain = CreateTips(dlg, g_tipMain, kMainTips);
}

uint32_t* ColorForButton(int id)
{
    switch (id) {
    case IDC_COL_TERM: return &g_s.customTerm;
    case IDC_COL_TEXT: return &g_s.customText;
    case IDC_COL_ACCENT: return &g_s.customAccent;
    case IDC_COL_BACK: return &g_s.customBack;
    }
    return nullptr;
}

void DrawColorButton(const DRAWITEMSTRUCT* di)
{
    uint32_t* col = ColorForButton(static_cast<int>(di->CtlID));
    bool disabled = (di->itemState & ODS_DISABLED) != 0;
    RECT r = di->rcItem;
    UINT state = DFCS_BUTTONPUSH | ((di->itemState & ODS_SELECTED) ? DFCS_PUSHED : 0);
    DrawFrameControl(di->hDC, &r, DFC_BUTTON, state);
    int h = r.bottom - r.top;
    RECT sw = { r.left + 4, r.top + 4, r.left + 4 + (h - 8), r.bottom - 4 };
    COLORREF c = col ? ToColorRef(*col) : RGB(0, 0, 0);
    if (disabled) c = GetSysColor(COLOR_BTNSHADOW);
    HBRUSH b = CreateSolidBrush(c);
    FillRect(di->hDC, &sw, b);
    DeleteObject(b);
    FrameRect(di->hDC, &sw, static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
    wchar_t text[64] = {};
    GetWindowTextW(di->hwndItem, text, 64);
    RECT tr = { sw.right + 4, r.top, r.right - 3, r.bottom };
    SetBkMode(di->hDC, TRANSPARENT);
    SetTextColor(di->hDC, GetSysColor(disabled ? COLOR_GRAYTEXT : COLOR_BTNTEXT));
    DrawTextW(di->hDC, text, -1, &tr, DT_SINGLELINE | DT_VCENTER | DT_LEFT | DT_END_ELLIPSIS | DT_NOPREFIX);
    if (di->itemState & ODS_FOCUS) {
        RECT fr = r;
        InflateRect(&fr, -3, -3);
        DrawFocusRect(di->hDC, &fr);
    }
}

void PickColor(HWND dlg, int id)
{
    uint32_t* col = ColorForButton(id);
    if (!col) return;
    static COLORREF custom[16] = {};
    CHOOSECOLORW cc{ sizeof(cc) };
    cc.hwndOwner = dlg;
    cc.rgbResult = ToColorRef(*col);
    cc.lpCustColors = custom;
    cc.Flags = CC_FULLOPEN | CC_RGBINIT;
    if (ChooseColorW(&cc)) {
        *col = FromColorRef(cc.rgbResult);
        InvalidateRect(GetDlgItem(dlg, id), nullptr, TRUE);
    }
}

void RunTest(HWND dlg)
{
    ReadControls(dlg);
    g_s.Save(true);   // the test run reads the "Test" key (/test) - the real settings stay untouched

    wchar_t exe[MAX_PATH];
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    std::wstring cmd = L"\"" + std::wstring(exe) + L"\" /s /test";
    STARTUPINFOW si{ sizeof(si) };
    PROCESS_INFORMATION pi{};
    if (CreateProcessW(nullptr, &cmd[0], nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
}

void ShowAbout(HWND dlg)
{
    TermDb builtin;
    builtin.LoadBuiltIn();
    std::wstring text = Format(Tr(L"about.text").c_str(), VER_STRING_W, static_cast<int>(builtin.terms.size()),
                               static_cast<int>(builtin.groups.size()));
    MessageBoxW(dlg, text.c_str(), Tr(L"about.title").c_str(), MB_ICONINFORMATION);
}

void OnKonami(HWND dlg)
{
    if (g_s.konami) {
        MessageBoxW(dlg, Tr(L"konami.again").c_str(), APP_NAME, MB_ICONINFORMATION);
        return;
    }
    g_s.konami = true;
    g_s.SaveKonamiFlag();
    g_s.theme = THEME_PARTY;
    FillThemes(dlg);
    UpdateColorButtons(dlg);
    UpdateHint(dlg);
    MessageBoxW(dlg, Tr(L"konami.ok").c_str(), APP_NAME, MB_ICONINFORMATION);
}

INT_PTR CALLBACK ConfigProc(HWND dlg, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_INITDIALOG: {
        g_dlg = dlg;
        HICON icon = LoadIconW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(IDI_APP));
        SendMessageW(dlg, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(icon));
        SendMessageW(dlg, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(icon));

        SendDlgItemMessageW(dlg, IDC_TERMSIZE, TBM_SETRANGE, TRUE, MAKELPARAM(1, 10));
        SendDlgItemMessageW(dlg, IDC_SPEED, TBM_SETRANGE, TRUE, MAKELPARAM(1, 10));
        SendDlgItemMessageW(dlg, IDC_DISPLAY, TBM_SETRANGE, TRUE, MAKELPARAM(3, 30));
        SendDlgItemMessageW(dlg, IDC_DISPLAY, TBM_SETTICFREQ, 3, 0);
        FillFonts(dlg);

        HWND lv = GetDlgItem(dlg, IDC_GROUPS);
        ListView_SetExtendedListViewStyle(lv, LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
        RECT rc;
        GetClientRect(lv, &rc);
        LVCOLUMNW col{};
        col.mask = LVCF_WIDTH;
        col.cx = rc.right - GetSystemMetrics(SM_CXVSCROLL) - 2;
        ListView_InsertColumn(lv, 0, &col);

        ApplyLanguage(dlg);
        g_hook = SetWindowsHookExW(WH_KEYBOARD, KeyHook, nullptr, GetCurrentThreadId());
        return TRUE;
    }
    case WM_DESTROY:
        if (g_hook) UnhookWindowsHookEx(g_hook);
        g_hook = nullptr;
        g_dlg = nullptr;
        g_tipMain = nullptr;
        break;
    case WM_APP_KONAMI:
        OnKonami(dlg);
        return TRUE;
    case WM_APP_KONAMI_PROGRESS:
        g_konamiLeds = static_cast<int>(wp);
        InvalidateRect(GetDlgItem(dlg, IDC_KONAMI_LEDS), nullptr, FALSE);
        return TRUE;
    case WM_HSCROLL:
        UpdateTrackLabels(dlg);
        return TRUE;
    case WM_DRAWITEM: {
        auto* di = reinterpret_cast<const DRAWITEMSTRUCT*>(lp);
        if (di->CtlID == IDC_KONAMI_LEDS) DrawLeds(di);
        else DrawColorButton(di);
        return TRUE;
    }
    case WM_NOTIFY: {
        auto* hdr = reinterpret_cast<NMHDR*>(lp);
        if (hdr->idFrom == IDC_HINT && (hdr->code == NM_CLICK || hdr->code == NM_RETURN)) {
            if (g_hintLevel < kHintLevels - 1) ++g_hintLevel;
            UpdateHint(dlg);
            return TRUE;
        }
        if (hdr->idFrom == IDC_GROUPS && hdr->code == LVN_ITEMCHANGED && !g_filling) {
            auto* nm = reinterpret_cast<NMLISTVIEW*>(lp);
            if (nm->uChanged & LVIF_STATE) UpdateTopicInfo(dlg);
        }
        break;
    }
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDC_THEME:
            if (HIWORD(wp) == CBN_SELCHANGE) {
                int theme = SelectedTheme(dlg);
                if (g_themes[theme].secret && !g_s.konami) {
                    SelectThemeItem(dlg, g_lastTheme);   // step back, then tell the user what to do
                    MessageBoxW(dlg, Tr(L"locked.text").c_str(), APP_NAME, MB_ICONINFORMATION);
                } else {
                    g_lastTheme = theme;
                }
                UpdateColorButtons(dlg);
            }
            return TRUE;
        case IDC_LANGUAGE:
            if (HIWORD(wp) == CBN_SELCHANGE) {
                ReadControls(dlg);   // keep everything the user changed so far
                SetLanguage(g_s.language);
                ApplyLanguage(dlg);
            }
            return TRUE;
        case IDC_COL_TERM:
        case IDC_COL_TEXT:
        case IDC_COL_ACCENT:
        case IDC_COL_BACK:
            PickColor(dlg, LOWORD(wp));
            return TRUE;
        case IDC_EGGS:
            EnableWindow(GetDlgItem(dlg, IDC_EGGS_SELECT), IsDlgButtonChecked(dlg, IDC_EGGS) == BST_CHECKED);
            return TRUE;
        case IDC_EGGS_SELECT: {
            uint32_t mask = g_s.eggMask;
            if (DialogBoxParamW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(IDD_EGGS), dlg, EggsProc,
                                reinterpret_cast<LPARAM>(&mask)) == IDOK)
                g_s.eggMask = mask;
            return TRUE;
        }
        case IDC_ALL:
        case IDC_NONE: {
            HWND lv = GetDlgItem(dlg, IDC_GROUPS);
            int n = ListView_GetItemCount(lv);
            for (int i = 0; i < n; ++i) ListView_SetCheckState(lv, i, LOWORD(wp) == IDC_ALL);
            UpdateTopicInfo(dlg);
            return TRUE;
        }
        case IDC_CUSTOM: {
            ReadGroupChecks(dlg);
            std::wstring text = g_s.customTerms;
            if (DialogBoxParamW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(IDD_CUSTOM), dlg, CustomProc,
                                reinterpret_cast<LPARAM>(&text)) == IDOK) {
                g_s.customTerms = text;
                RebuildDb();
                FillGroups(dlg);
            }
            return TRUE;
        }
        case IDC_ABOUT:
            ShowAbout(dlg);
            return TRUE;
        case IDC_DEFAULTS: {
            Settings d;
            d.customTerms = g_s.customTerms;
            d.konami = g_s.konami;
            d.language = g_s.language;   // the language is not a "look" setting - keep it
            g_s = d;
            LoadControls(dlg);
            return TRUE;
        }
        case IDC_TEST:
            RunTest(dlg);
            return TRUE;
        case IDOK:
            ReadControls(dlg);
            g_s.Save(false);
            EndDialog(dlg, IDOK);
            return TRUE;
        case IDCANCEL:
            EndDialog(dlg, IDCANCEL);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

}  // namespace

int ShowConfigDialog(HWND parent)
{
    INITCOMMONCONTROLSEX icc{ sizeof(icc), ICC_WIN95_CLASSES | ICC_BAR_CLASSES | ICC_LISTVIEW_CLASSES |
                                                ICC_LINK_CLASS };
    InitCommonControlsEx(&icc);
    g_s.Load(false);
    g_langs = AvailableLanguages();
    SetLanguage(g_s.language);
    RebuildDb();
    g_monoFont = CreateFontW(-13, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                             CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, L"Consolas");
    DialogBoxParamW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(IDD_CONFIG), parent, ConfigProc, 0);
    if (g_monoFont) DeleteObject(g_monoFont);
    g_monoFont = nullptr;
    return 0;
}
