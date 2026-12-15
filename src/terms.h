// SPDX-License-Identifier: GPL-3.0-or-later
// CCNerdScreenSaver - Copyright (c) 2026 Markus Debus, CITRO Computer
// See LICENSE and NOTICE for details.
#pragma once

#include "common.h"

struct Settings;

struct Term {
    std::wstring term;
    std::wstring longForm;
    std::wstring text;
    int group = 0;
};

struct TermGroup {
    std::wstring id;
    std::wstring name;
    int count = 0;
    bool custom = false;
};

struct ParseResult {
    int terms = 0;
    int ignored = 0;
};

class TermDb {
public:
    std::vector<TermGroup> groups;
    std::vector<Term> terms;

    void Clear();
    bool LoadBuiltIn();
    ParseResult LoadCustom(const std::wstring& text);
    int FindGroup(const std::wstring& id) const;

    static std::wstring BuiltInText();

private:
    ParseResult Parse(const std::wstring& text, bool custom);
};

// Draws terms from the enabled groups like cards from a shuffled deck: no repeats until all were shown.
class TermPicker {
public:
    void Init(const TermDb& db, const Settings& s);
    const Term* Next();
    int PoolSize() const { return static_cast<int>(pool_.size()); }

private:
    const TermDb* db_ = nullptr;
    std::vector<int> pool_;
    std::vector<int> bag_;
    int last_ = -1;
};
