// SPDX-License-Identifier: GPL-3.0-or-later
// CCNerdScreenSaver - Copyright (c) 2026 Markus Debus, CITRO Computer
// See LICENSE and NOTICE for details.

#include "common.h"

#include <cstdarg>
#include <cwctype>
#include <shlobj.h>

std::mt19937& Rng()
{
    static std::mt19937 rng(static_cast<unsigned>(GetTickCount64() ^ (GetCurrentProcessId() << 16)));
    return rng;
}

double Rand01()
{
    return std::uniform_real_distribution<double>(0.0, 1.0)(Rng());
}

double RandRange(double lo, double hi)
{
    return lo + (hi - lo) * Rand01();
}

int RandInt(int lo, int hi)
{
    if (hi <= lo) return lo;
    return std::uniform_int_distribution<int>(lo, hi)(Rng());
}

D2D1_COLOR_F ColorRGB(uint32_t rgb, float a)
{
    return D2D1::ColorF(((rgb >> 16) & 0xFF) / 255.0f, ((rgb >> 8) & 0xFF) / 255.0f, (rgb & 0xFF) / 255.0f, a);
}

D2D1_COLOR_F ColorRef(COLORREF c, float a)
{
    return D2D1::ColorF(GetRValue(c) / 255.0f, GetGValue(c) / 255.0f, GetBValue(c) / 255.0f, a);
}

COLORREF ToColorRef(uint32_t rgb)
{
    return RGB((rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF);
}

uint32_t FromColorRef(COLORREF c)
{
    return (static_cast<uint32_t>(GetRValue(c)) << 16) | (static_cast<uint32_t>(GetGValue(c)) << 8) | GetBValue(c);
}

D2D1_COLOR_F ColorHSV(float h, float s, float v, float a)
{
    h = h - std::floor(h);
    float r = v, g = v, b = v;
    if (s > 0.0f) {
        float hh = h * 6.0f;
        int i = static_cast<int>(hh) % 6;
        float f = hh - std::floor(hh);
        float p = v * (1 - s), q = v * (1 - s * f), t = v * (1 - s * (1 - f));
        switch (i) {
        case 0: r = v; g = t; b = p; break;
        case 1: r = q; g = v; b = p; break;
        case 2: r = p; g = v; b = t; break;
        case 3: r = p; g = q; b = v; break;
        case 4: r = t; g = p; b = v; break;
        default: r = v; g = p; b = q; break;
        }
    }
    return D2D1::ColorF(r, g, b, a);
}

D2D1_COLOR_F ColorLerp(const D2D1_COLOR_F& a, const D2D1_COLOR_F& b, float t)
{
    return D2D1::ColorF(a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t, a.a + (b.a - a.a) * t);
}

D2D1_COLOR_F WithAlpha(D2D1_COLOR_F c, float a)
{
    c.a = a;
    return c;
}

std::wstring Utf8ToWide(const char* s, size_t len)
{
    if (len == 0) return std::wstring();
    int n = MultiByteToWideChar(CP_UTF8, 0, s, static_cast<int>(len), nullptr, 0);
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s, static_cast<int>(len), &w[0], n);
    return w;
}

std::string WideToUtf8(const std::wstring& s)
{
    if (s.empty()) return std::string();
    int n = WideCharToMultiByte(CP_UTF8, 0, s.c_str(), static_cast<int>(s.size()), nullptr, 0, nullptr, nullptr);
    std::string r(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, s.c_str(), static_cast<int>(s.size()), &r[0], n, nullptr, nullptr);
    return r;
}

std::wstring Trim(const std::wstring& s)
{
    size_t a = 0, b = s.size();
    while (a < b && std::iswspace(s[a])) ++a;
    while (b > a && std::iswspace(s[b - 1])) --b;
    return s.substr(a, b - a);
}

std::wstring Format(const wchar_t* fmt, ...)
{
    wchar_t buf[1024];
    va_list ap;
    va_start(ap, fmt);
    _vsnwprintf_s(buf, _countof(buf), _TRUNCATE, fmt, ap);
    va_end(ap);
    return buf;
}

std::wstring ToUpper(std::wstring s)
{
    for (auto& c : s) c = static_cast<wchar_t>(std::towupper(c));
    return s;
}

bool ReadTextFile(const std::wstring& path, std::wstring& out)
{
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(h, &size) || size.QuadPart > 16 * 1024 * 1024) {
        CloseHandle(h);
        return false;
    }
    std::string data(static_cast<size_t>(size.QuadPart), '\0');
    DWORD read = 0;
    BOOL ok = data.empty() ? TRUE : ReadFile(h, &data[0], static_cast<DWORD>(data.size()), &read, nullptr);
    CloseHandle(h);
    if (!ok) return false;
    data.resize(read);
    size_t off = (data.size() >= 3 && static_cast<unsigned char>(data[0]) == 0xEF &&
                  static_cast<unsigned char>(data[1]) == 0xBB && static_cast<unsigned char>(data[2]) == 0xBF) ? 3 : 0;
    out = Utf8ToWide(data.data() + off, data.size() - off);
    return true;
}

bool WriteTextFile(const std::wstring& path, const std::wstring& text)
{
    // Normalize line endings to CRLF so that Notepad users are happy.
    std::wstring norm;
    norm.reserve(text.size() + 64);
    for (size_t i = 0; i < text.size(); ++i) {
        wchar_t c = text[i];
        if (c == L'\r') continue;
        if (c == L'\n') norm += L"\r\n";
        else norm += c;
    }
    std::string data = WideToUtf8(norm);
    HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    BOOL ok = data.empty() ? TRUE : WriteFile(h, data.data(), static_cast<DWORD>(data.size()), &written, nullptr);
    CloseHandle(h);
    return ok && written == data.size();
}

std::wstring AppDataDir()
{
    wchar_t path[MAX_PATH] = {};
    if (FAILED(SHGetFolderPathW(nullptr, CSIDL_APPDATA, nullptr, 0, path))) return L".";
    std::wstring dir = std::wstring(path) + L"\\" APP_NAME;
    CreateDirectoryW(dir.c_str(), nullptr);
    return dir;
}
