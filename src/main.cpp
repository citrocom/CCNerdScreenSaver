// SPDX-License-Identifier: GPL-3.0-or-later
// CCNerdScreenSaver - Copyright (c) 2026 Markus Debus, CITRO Computer
// See LICENSE and NOTICE for details.
//
// Command line:
//   /s              run full screen
//   /c, /c:<hwnd>   settings dialog
//   /p <hwnd>       preview inside the given window
//   (none)          settings dialog
// Extras (for testing and for nerds):
//   /test           use the "Test" settings written by the settings dialog
//   /egg:<name>     force an easter egg: bsod, guru, logo, duck, ram, xmas, newyear, progday,
//                   sysadmin, towel, pi, april, halloween, friday13

#include <objbase.h>
#include <shellapi.h>

#include "common.h"
#include "config_dialog.h"
#include "saver.h"

static HWND ParseHwnd(const std::wstring& s)
{
    if (s.empty()) return nullptr;
    return reinterpret_cast<HWND>(static_cast<INT_PTR>(_wcstoui64(s.c_str(), nullptr, 10)));
}

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int)
{
    // Per-monitor DPI awareness is declared in the manifest; this is a fallback for older systems.
    SetProcessDPIAware();
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    char mode = 'c';
    HWND hwnd = nullptr;
    SaverOptions opt;

    for (int i = 1; argv && i < argc; ++i) {
        std::wstring a = argv[i];
        if (a.size() < 2 || (a[0] != L'/' && a[0] != L'-')) continue;
        std::wstring lower = a.substr(1);
        for (auto& c : lower) c = static_cast<wchar_t>(towlower(c));
        if (lower.compare(0, 4, L"egg:") == 0) {
            opt.egg = lower.substr(4);
        } else if (lower == L"test") {
            opt.test = true;
        } else if (lower[0] == L's') {
            mode = 's';
        } else if (lower[0] == L'p' || lower[0] == L'l') {
            mode = 'p';
            if (lower.size() > 2 && lower[1] == L':') hwnd = ParseHwnd(lower.substr(2));
            else if (i + 1 < argc) hwnd = ParseHwnd(argv[++i]);
        } else if (lower[0] == L'c') {
            mode = 'c';
            if (lower.size() > 2 && lower[1] == L':') hwnd = ParseHwnd(lower.substr(2));
            else if (i + 1 < argc && argv[i + 1][0] != L'/' && argv[i + 1][0] != L'-') hwnd = ParseHwnd(argv[++i]);
        } else if (lower[0] == L'a') {
            mode = 'a';   // password change (Windows 9x) - not supported
        }
    }
    if (argv) LocalFree(argv);

    int rc = 0;
    switch (mode) {
    case 's':
        rc = RunSaver(opt);
        break;
    case 'p':
        if (hwnd && IsWindow(hwnd)) {
            opt.preview = true;
            opt.parent = hwnd;
            rc = RunSaver(opt);
        }
        break;
    case 'a':
        break;
    default:
        rc = ShowConfigDialog(hwnd && IsWindow(hwnd) ? hwnd : nullptr);
        break;
    }
    CoUninitialize();
    return rc;
}
