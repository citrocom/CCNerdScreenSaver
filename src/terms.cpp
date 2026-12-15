// SPDX-License-Identifier: GPL-3.0-or-later
// CCNerdScreenSaver - Copyright (c) 2026 Markus Debus, CITRO Computer
// See LICENSE and NOTICE for details.

#include "terms.h"

#include <algorithm>

#include "settings.h"

void TermDb::Clear()
{
    groups.clear();
    terms.clear();
}

int TermDb::FindGroup(const std::wstring& id) const
{
    for (size_t i = 0; i < groups.size(); ++i)
        if (_wcsicmp(groups[i].id.c_str(), id.c_str()) == 0) return static_cast<int>(i);
    return -1;
}

std::wstring TermDb::BuiltInText()
{
    HMODULE mod = GetModuleHandleW(nullptr);
    HRSRC res = FindResourceW(mod, MAKEINTRESOURCEW(IDR_TERMS), MAKEINTRESOURCEW(10) /* RT_RCDATA */);
    if (!res) return std::wstring();
    HGLOBAL h = LoadResource(mod, res);
    DWORD size = SizeofResource(mod, res);
    const char* data = h ? static_cast<const char*>(LockResource(h)) : nullptr;
    if (!data || size == 0) return std::wstring();
    if (size >= 3 && static_cast<unsigned char>(data[0]) == 0xEF) { data += 3; size -= 3; }
    return Utf8ToWide(data, size);
}

bool TermDb::LoadBuiltIn()
{
    std::wstring text = BuiltInText();
    if (text.empty()) return false;
    Parse(text, false);
    return true;
}

ParseResult TermDb::LoadCustom(const std::wstring& text)
{
    return Parse(text, true);
}

// Splits at unescaped '|' and turns "\|" into '|'.
static std::vector<std::wstring> SplitFields(const std::wstring& line)
{
    std::vector<std::wstring> out(1);
    for (size_t i = 0; i < line.size(); ++i) {
        wchar_t c = line[i];
        if (c == L'\\' && i + 1 < line.size() && line[i + 1] == L'|') {
            out.back() += L'|';
            ++i;
        } else if (c == L'|') {
            out.emplace_back();
        } else {
            out.back() += c;
        }
    }
    for (auto& f : out) f = Trim(f);
    return out;
}

ParseResult TermDb::Parse(const std::wstring& text, bool custom)
{
    ParseResult result;
    int current = -1;
    if (custom) {
        current = FindGroup(L"custom");
        if (current < 0) {
            groups.push_back({ L"custom", L"Custom terms", 0, true });
            current = static_cast<int>(groups.size()) - 1;
        }
    }
    size_t pos = 0;
    while (pos <= text.size()) {
        size_t end = text.find(L'\n', pos);
        if (end == std::wstring::npos) end = text.size();
        std::wstring line = Trim(text.substr(pos, end - pos));
        pos = end + 1;
        if (line.empty() || line[0] == L'#') continue;

        if (line.compare(0, 6, L"@group") == 0) {
            auto f = SplitFields(line.substr(6));
            std::wstring id = f.size() > 0 ? f[0] : L"";
            std::wstring name = f.size() > 1 ? f[1] : id;
            if (id.empty()) { ++result.ignored; continue; }
            if (custom && id.compare(0, 7, L"custom-") != 0 && _wcsicmp(id.c_str(), L"custom") != 0)
                id = L"custom-" + id;   // keep custom groups apart from the built-in ones
            current = FindGroup(id);
            if (current < 0) {
                groups.push_back({ id, name.empty() ? id : name, 0, custom });
                current = static_cast<int>(groups.size()) - 1;
            }
            continue;
        }

        auto f = SplitFields(line);
        if (current < 0 || f.size() < 2 || f[0].empty() || f.size() > 3) {
            ++result.ignored;
            continue;
        }
        Term t;
        t.term = f[0];
        if (f.size() == 3) {
            t.longForm = f[1];
            t.text = f[2];
        } else {
            t.text = f[1];
        }
        if (t.term.size() > 64) t.term.resize(64);
        if (t.longForm.size() > 160) t.longForm.resize(160);
        if (t.text.size() > 400) t.text.resize(400);
        t.group = current;
        terms.push_back(t);
        groups[current].count++;
        ++result.terms;
    }
    return result;
}

void TermPicker::Init(const TermDb& db, const Settings& s)
{
    db_ = &db;
    pool_.clear();
    bag_.clear();
    for (size_t i = 0; i < db.terms.size(); ++i)
        if (s.IsGroupEnabled(db.groups[db.terms[i].group].id)) pool_.push_back(static_cast<int>(i));
}

const Term* TermPicker::Next()
{
    if (pool_.empty()) return nullptr;
    if (bag_.empty()) {
        bag_ = pool_;
        std::shuffle(bag_.begin(), bag_.end(), Rng());
        if (bag_.size() > 1 && bag_.back() == last_) std::swap(bag_.front(), bag_.back());
    }
    last_ = bag_.back();
    bag_.pop_back();
    return &db_->terms[last_];
}
