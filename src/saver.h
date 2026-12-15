// SPDX-License-Identifier: GPL-3.0-or-later
// CCNerdScreenSaver - Copyright (c) 2026 Markus Debus, CITRO Computer
// See LICENSE and NOTICE for details.
#pragma once

#include <map>

#include "common.h"
#include "settings.h"
#include "terms.h"

struct SaverOptions {
    bool preview = false;
    HWND parent = nullptr;
    bool test = false;          // use the "Test" settings written by the settings dialog
    std::wstring egg;           // /egg:<name> - force an easter egg (for testing)
};

int RunSaver(const SaverOptions& options);

enum DateEventId {
    EVT_NONE = 0, EVT_XMAS, EVT_NEWYEAR, EVT_PROGDAY, EVT_SYSADMIN, EVT_TOWEL, EVT_PI, EVT_APRIL, EVT_HALLOWEEN,
    EVT_FRIDAY13
};

struct DateEvent {
    int id = EVT_NONE;
    std::wstring title, longForm, text;
    bool snow = false;
    bool confetti = false;
};

DateEvent GetDateEvent(const std::wstring& forced);

struct SaverContext {
    Settings settings;
    TermDb db;
    TermPicker picker;
    bool preview = false;
    std::wstring forcedEgg;
    DateEvent dateEvent;
    std::map<long long, const Term*> feed;   // shared term sequence for "same term on all monitors"
    int termsShown = 0;
    std::wstring user, host;
    ID2D1Factory* d2d = nullptr;
    IDWriteFactory* dw = nullptr;

    const Term* GetTerm(int slot, int seq);
};

extern SaverContext* g_ctx;
