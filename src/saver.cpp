// SPDX-License-Identifier: GPL-3.0-or-later
// CCNerdScreenSaver - Copyright (c) 2026 Markus Debus, CITRO Computer
// See LICENSE and NOTICE for details.
//
// Screen saver runtime: one window per monitor (or the preview window), frame loop and exit handling.

#include "saver.h"

#include <algorithm>
#include <ctime>
#include <cwctype>
#include <memory>
#include <mmsystem.h>

#include "nerd_view.h"

SaverContext* g_ctx = nullptr;

namespace {

const wchar_t kWndClass[] = L"CCNerdScreenSaverWindow";

std::vector<std::unique_ptr<NerdView>> g_views;
POINT g_startCursor{};
ULONGLONG g_startTick = 0;
bool g_quit = false;

void RequestQuit()
{
    if (g_ctx && g_ctx->preview) return;
    if (GetTickCount64() - g_startTick < 600) return;   // ignore events while the windows appear
    g_quit = true;
    PostQuitMessage(0);
}

NerdView* FindView(HWND hwnd)
{
    for (auto& v : g_views)
        if (v->Hwnd() == hwnd) return v.get();
    return nullptr;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_SETCURSOR:
        if (!g_ctx->preview) {
            SetCursor(nullptr);
            return TRUE;
        }
        break;
    case WM_MOUSEMOVE:
        if (!g_ctx->preview) {
            POINT p;
            GetCursorPos(&p);
            if (std::abs(p.x - g_startCursor.x) > 8 || std::abs(p.y - g_startCursor.y) > 8) RequestQuit();
        }
        return 0;
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
    case WM_MBUTTONDOWN:
    case WM_XBUTTONDOWN:
    case WM_MOUSEWHEEL:
        RequestQuit();
        return 0;
    case WM_ACTIVATEAPP:
        if (!wp) RequestQuit();
        return 0;
    case WM_SYSCOMMAND:
        if ((wp & 0xFFF0) == SC_SCREENSAVE || (wp & 0xFFF0) == SC_MONITORPOWER) return 0;
        break;
    case WM_SIZE:
        if (NerdView* v = FindView(hwnd)) v->OnResize();
        return 0;
    case WM_ERASEBKGND:
        if (!FindView(hwnd)) break;   // unused monitors: let Windows paint them black (class brush)
        return 1;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        BeginPaint(hwnd, &ps);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_CLOSE:
        g_quit = true;
        PostQuitMessage(0);
        return 0;
    case WM_DESTROY:
        if (g_ctx->preview) {
            g_quit = true;
            PostQuitMessage(0);
        }
        return 0;
    default:
        break;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

struct MonitorList {
    std::vector<RECT> rects;
    int primary = 0;
};

BOOL CALLBACK EnumMonitorProc(HMONITOR mon, HDC, LPRECT, LPARAM lp)
{
    auto* list = reinterpret_cast<MonitorList*>(lp);
    MONITORINFO mi{ sizeof(mi) };
    GetMonitorInfoW(mon, &mi);
    if (mi.dwFlags & MONITORINFOF_PRIMARY) list->primary = static_cast<int>(list->rects.size());
    list->rects.push_back(mi.rcMonitor);
    return TRUE;
}

int LastFridayOfJuly(int year)
{
    std::tm tmv{};
    tmv.tm_year = year - 1900;
    tmv.tm_mon = 6;
    tmv.tm_mday = 31;
    tmv.tm_hour = 12;
    std::mktime(&tmv);
    int back = (tmv.tm_wday - 5 + 7) % 7;
    return 31 - back;
}

}  // namespace

const Term* SaverContext::GetTerm(int slot, int seq)
{
    if (!settings.sameOnAll || preview) {
        const Term* t = picker.Next();
        if (t) ++termsShown;
        return t;
    }
    long long key = (static_cast<long long>(slot) << 32) | static_cast<unsigned>(seq);
    auto it = feed.find(key);
    if (it != feed.end()) return it->second;
    const Term* t = picker.Next();
    if (t) ++termsShown;
    feed[key] = t;
    if (feed.size() > 64) feed.erase(feed.begin());
    return t;
}

DateEvent GetDateEvent(const std::wstring& forced)
{
    DateEvent e;
    SYSTEMTIME st;
    GetLocalTime(&st);
    int m = st.wMonth, d = st.wDay;
    std::tm tmv{};
    tmv.tm_year = st.wYear - 1900;
    tmv.tm_mon = m - 1;
    tmv.tm_mday = d;
    tmv.tm_hour = 12;
    std::mktime(&tmv);
    int yday = tmv.tm_yday + 1;
    bool friday13 = d == 13 && st.wDayOfWeek == 5;

    auto is = [&](const wchar_t* name, bool cond) { return forced.empty() ? cond : forced == name; };

    if (is(L"xmas", m == 12 && d >= 24 && d <= 26)) {
        e = { EVT_XMAS, L"Merry Christmas!", L"while (xmas) { eat(); sleep(); repeat(); }",
              L"Season's greetings to everybody on call. May your servers stay up and your tickets stay down.",
              true, false };
    } else if (is(L"newyear", (m == 12 && d == 31) || (m == 1 && d == 1))) {
        e = { EVT_NEWYEAR, L"Happy New Year!", L"year++;",
              L"Don't forget to update the year in your copyright notices. And maybe your passwords.", false, true };
    } else if (is(L"progday", yday == 256)) {
        e = { EVT_PROGDAY, L"Happy Programmer's Day!", L"Day 0x100 of the year",
              L"The 256th day of the year is Programmer's Day. Go ahead, push that commit. Not to production.",
              false, true };
    } else if (is(L"sysadmin", m == 7 && d == LastFridayOfJuly(st.wYear))) {
        e = { EVT_SYSADMIN, L"Happy SysAdmin Day!", L"System Administrator Appreciation Day",
              L"Have you thanked your sysadmin today? Cake is an accepted protocol.", false, true };
    } else if (is(L"towel", m == 5 && d == 25)) {
        e = { EVT_TOWEL, L"Happy Towel Day!", L"Don't panic.",
              L"A hoopy frood always knows where their towel is. The answer is still 42.", false, false };
    } else if (is(L"pi", m == 3 && d == 14)) {
        e = { EVT_PI, L"Happy Pi Day!", L"3.14159265358979323846264338327950288...",
              L"3/14 - the day of the most famous irrational number. Have some pie.", false, false };
    } else if (is(L"april", m == 4 && d == 1)) {
        e = { EVT_APRIL, L"April Fools' Day", L"RFC 2324 was published on this day in 1998",
              L"All explanations today are 100 % accurate. Mostly. Probably. Ask the teapot.", false, false };
    } else if (is(L"halloween", m == 10 && d == 31)) {
        e = { EVT_HALLOWEEN, L"Happy Halloween!", L"0xDEADBEEF",
              L"Beware of zombie processes, orphaned threads and haunted legacy code.", false, false };
    } else if (is(L"friday13", friday13)) {
        e = { EVT_FRIDAY13, L"Friday the 13th", L"if (friday && day == 13) deploy = false;",
              L"Not a good day for production deployments. Then again, no Friday is.", false, false };
    }
    return e;
}

int RunSaver(const SaverOptions& options)
{
    SaverContext ctx;
    g_ctx = &ctx;
    ctx.preview = options.preview;
    ctx.forcedEgg = options.egg;
    ctx.settings.Load(options.test);
    ctx.settings.ResolveRandomTheme();
    ctx.db.LoadBuiltIn();
    ctx.db.LoadCustom(ctx.settings.customTerms);
    ctx.picker.Init(ctx.db, ctx.settings);
    ctx.dateEvent = ctx.settings.EggOn(EGGBIT_DAYS) || !options.egg.empty() ? GetDateEvent(options.egg) : DateEvent();

    wchar_t buf[256];
    DWORD n = _countof(buf);
    ctx.user = GetUserNameW(buf, &n) ? buf : L"nerd";
    n = _countof(buf);
    ctx.host = GetComputerNameW(buf, &n) ? buf : L"localhost";
    for (auto& c : ctx.user) c = static_cast<wchar_t>(towlower(c));
    for (auto& c : ctx.host) c = static_cast<wchar_t>(towlower(c));

    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &ctx.d2d)) ||
        FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                   reinterpret_cast<IUnknown**>(&ctx.dw)))) {
        MessageBoxW(nullptr, L"Direct2D/DirectWrite is not available.", APP_NAME, MB_ICONERROR);
        g_ctx = nullptr;
        return 1;
    }

    HINSTANCE inst = GetModuleHandleW(nullptr);
    WNDCLASSEXW wc{ sizeof(wc) };
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = inst;
    wc.hIcon = LoadIconW(inst, MAKEINTRESOURCEW(IDI_APP));
    wc.hCursor = nullptr;
    wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    wc.lpszClassName = kWndClass;
    RegisterClassExW(&wc);

    GetCursorPos(&g_startCursor);
    g_startTick = GetTickCount64();
    g_quit = false;

    if (options.preview) {
        RECT rc;
        GetClientRect(options.parent, &rc);
        HWND hwnd = CreateWindowExW(0, kWndClass, APP_NAME, WS_CHILD | WS_VISIBLE, 0, 0, rc.right, rc.bottom,
                                    options.parent, nullptr, inst, nullptr);
        if (hwnd) g_views.push_back(std::make_unique<NerdView>(hwnd, 0, true));
    } else {
        MonitorList list;
        EnumDisplayMonitors(nullptr, nullptr, EnumMonitorProc, reinterpret_cast<LPARAM>(&list));
        if (list.rects.empty()) {
            RECT r{ 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN) };
            list.rects.push_back(r);
        }
        std::vector<int> use;
        const Settings& s = ctx.settings;
        if (s.monitorMode == MON_PRIMARY) use.push_back(list.primary);
        else if (s.monitorMode == MON_SPECIFIC)
            use.push_back(s.monitorIndex < static_cast<int>(list.rects.size()) ? s.monitorIndex : list.primary);
        else
            for (size_t i = 0; i < list.rects.size(); ++i) use.push_back(static_cast<int>(i));

        // Monitors that do not show the screen saver are blacked out.
        for (size_t i = 0; i < list.rects.size(); ++i) {
            const RECT& r = list.rects[i];
            bool active = std::find(use.begin(), use.end(), static_cast<int>(i)) != use.end();
            HWND hwnd = CreateWindowExW(WS_EX_TOPMOST, kWndClass, APP_NAME, WS_POPUP | WS_VISIBLE, r.left, r.top,
                                        r.right - r.left, r.bottom - r.top, nullptr, nullptr, inst, nullptr);
            if (hwnd && active)
                g_views.push_back(std::make_unique<NerdView>(hwnd, static_cast<int>(g_views.size()), false));
        }
        if (!g_views.empty()) SetForegroundWindow(g_views.front()->Hwnd());
    }

    timeBeginPeriod(1);
    LARGE_INTEGER freq, start, now;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start);
    double last = 0;
    const double frame = 1.0 / 60.0;
    MSG msg;
    while (!g_quit) {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) { g_quit = true; break; }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (g_quit) break;
        QueryPerformanceCounter(&now);
        double t = static_cast<double>(now.QuadPart - start.QuadPart) / freq.QuadPart;
        double dt = std::min(0.1, t - last);
        last = t;
        for (auto& v : g_views) v->Frame(t, dt);

        QueryPerformanceCounter(&now);
        double spent = static_cast<double>(now.QuadPart - start.QuadPart) / freq.QuadPart - t;
        if (spent < frame) Sleep(static_cast<DWORD>((frame - spent) * 1000.0));
    }
    timeEndPeriod(1);

    g_views.clear();
    SafeRelease(ctx.dw);
    SafeRelease(ctx.d2d);
    g_ctx = nullptr;
    return 0;
}
