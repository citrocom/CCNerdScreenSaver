// SPDX-License-Identifier: GPL-3.0-or-later
// CCNerdScreenSaver - Copyright (c) 2026 Markus Debus, CITRO Computer
// See LICENSE and NOTICE for details.
#pragma once

#include <windows.h>
#include <d2d1.h>
#include <dwrite.h>
#include <cstdint>
#include <cmath>
#include <random>
#include <string>
#include <vector>

#include "resource.h"

#define APP_NAME L"CCNerdScreenSaver"

template <class T> inline void SafeRelease(T*& p)
{
    if (p) { p->Release(); p = nullptr; }
}

std::mt19937& Rng();
double Rand01();                         // [0, 1)
double RandRange(double lo, double hi);  // [lo, hi)
int RandInt(int lo, int hi);             // [lo, hi] inclusive

D2D1_COLOR_F ColorRGB(uint32_t rgb, float a = 1.0f);   // 0xRRGGBB
D2D1_COLOR_F ColorRef(COLORREF c, float a = 1.0f);
COLORREF ToColorRef(uint32_t rgb);
uint32_t FromColorRef(COLORREF c);
D2D1_COLOR_F ColorHSV(float h, float s, float v, float a = 1.0f); // h in [0,1)
D2D1_COLOR_F ColorLerp(const D2D1_COLOR_F& a, const D2D1_COLOR_F& b, float t);
D2D1_COLOR_F WithAlpha(D2D1_COLOR_F c, float a);

std::wstring Utf8ToWide(const char* s, size_t len);
std::string WideToUtf8(const std::wstring& s);
std::wstring Trim(const std::wstring& s);
std::wstring Format(const wchar_t* fmt, ...);
std::wstring ToUpper(std::wstring s);

// Reads a whole UTF-8 text file (BOM tolerated). Returns false if the file cannot be read.
bool ReadTextFile(const std::wstring& path, std::wstring& out);
bool WriteTextFile(const std::wstring& path, const std::wstring& text);

std::wstring AppDataDir();   // %APPDATA%\CCNerdScreenSaver (created on demand)
