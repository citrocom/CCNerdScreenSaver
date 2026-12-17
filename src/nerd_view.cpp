// SPDX-License-Identifier: GPL-3.0-or-later
// CCNerdScreenSaver - Copyright (c) 2026 Markus Debus, CITRO Computer
// See LICENSE and NOTICE for details.
//
// Rendering of one screen: background effects, term cards, status bar, overlays and easter eggs.

#include "nerd_view.h"

#include <algorithm>
#include <ctime>
#include <dxgiformat.h>

#include "saver.h"

namespace {

const wchar_t kDecodeChars[] = L"!<>-_\\/[]{}=+*^?#@$%&0123456789ABCDEF";

const wchar_t* const kPrompts[] = {
    L"$ man ", L"C:\\> help ", L"PS> Get-Help ", L"~# whatis ", L"> define ", L"nerd@localhost:~$ explain ",
    L"READY. LOAD \"", L"guest@mainframe:/$ apropos ",
};

const wchar_t* const kDuckLines[] = {
    L"Quack. Have you tried explaining it to me?",
    L"It's always DNS.",
    L"Did you check the logs?",
    L"Works on my pond.",
    L"Have you tried turning it off and on again?",
    L"Quack overflow. Core dumped.",
    L"I found your bug. It's a feature now.",
    L"sudo quack",
};

const wchar_t* const kTeapot =
    L"      ( (\n"
    L"       ) )\n"
    L"    .-------.\n"
    L" __/   418   \\__\n"
    L"(__|  I'M A  |  )\n"
    L"   |  TEAPOT |_/\n"
    L"    \\_______/";

const wchar_t* const kHexWords[] = {
    L"NERD", L"HELLO WORLD", L"DEADBEEF", L"42", L"RTFM", L"COFFEE", L"CITRO", L"PEBKAC", L"GURU", L"SUDO",
    L"0xCAFE", L"NO CARRIER", L"ATH0", L"LOL", L"BOFH",
};

uint32_t Hash(uint32_t a, uint32_t b)
{
    uint32_t h = a * 0x9E3779B1u ^ (b + 0x7F4A7C15u) * 0x85EBCA77u;
    h ^= h >> 15;
    h *= 0x2C1B3C6Du;
    h ^= h >> 12;
    return h;
}

float Clamp01(double v)
{
    return static_cast<float>(v < 0 ? 0 : (v > 1 ? 1 : v));
}

double SpeedFactor()
{
    return std::pow(2.0, (g_ctx->settings.speed - 5) / 3.0);   // 1 -> 0.4x, 5 -> 1x, 10 -> 3.2x
}

}  // namespace

// ---------------------------------------------------------------------------------------------------------------
// Card helpers

void NerdView::Card::Release()
{
    SafeRelease(tagL);
    SafeRelease(idL);
    SafeRelease(promptL);
    SafeRelease(longL);
    SafeRelease(textL);
    active = false;
}

// ---------------------------------------------------------------------------------------------------------------
// Construction / resources

NerdView::NerdView(HWND hwnd, int index, bool preview) : hwnd_(hwnd), index_(index), preview_(preview)
{
    const Settings& s = g_ctx->settings;
    bgType_ = s.background == BG_RANDOM ? RandInt(BG_STARFIELD, BG_NETWORK) : s.background;
    int n = preview_ ? 1 : s.cardsPerScreen;
    cards_.resize(n);
    seq_.assign(n, 0);
    nextStart_.resize(n);
    for (int i = 0; i < n; ++i) nextStart_[i] = 0.5 + i * 2.3;
    nextEggAt_ = RandRange(70.0, 180.0);
}

NerdView::~NerdView()
{
    for (auto& c : cards_) c.Release();
    ReleaseTextFormats();
    DiscardDeviceResources();
}

bool NerdView::CreateDeviceResources()
{
    if (rt_) return true;
    RECT rc;
    GetClientRect(hwnd_, &rc);
    D2D1_SIZE_U size = D2D1::SizeU(std::max<LONG>(1, rc.right - rc.left), std::max<LONG>(1, rc.bottom - rc.top));
    D2D1_RENDER_TARGET_PROPERTIES props =
        D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT, D2D1::PixelFormat(), 96.0f, 96.0f);
    D2D1_HWND_RENDER_TARGET_PROPERTIES hprops =
        D2D1::HwndRenderTargetProperties(hwnd_, size, D2D1_PRESENT_OPTIONS_IMMEDIATELY);
    HRESULT hr = g_ctx->d2d->CreateHwndRenderTarget(props, hprops, &rt_);
    if (FAILED(hr)) {
        props.type = D2D1_RENDER_TARGET_TYPE_SOFTWARE;
        hr = g_ctx->d2d->CreateHwndRenderTarget(props, hprops, &rt_);
    }
    if (FAILED(hr)) return false;
    rt_->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    rt_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1), &brush_);
    rt_->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0, 0), &hidden_);

    W_ = static_cast<float>(size.width);
    H_ = static_cast<float>(size.height);

    // CRT scanline pattern: 1 dark line every 3 pixels.
    ID2D1BitmapRenderTarget* brt = nullptr;
    if (SUCCEEDED(rt_->CreateCompatibleRenderTarget(D2D1::SizeF(1, 3), D2D1::SizeU(1, 3),
                                                    D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                                                      D2D1_ALPHA_MODE_PREMULTIPLIED),
                                                    D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS_NONE, &brt))) {
        ID2D1SolidColorBrush* b = nullptr;
        brt->BeginDraw();
        brt->Clear(D2D1::ColorF(0, 0, 0, 0));
        if (SUCCEEDED(brt->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0, 0.32f), &b))) {
            brt->FillRectangle(D2D1::RectF(0, 2, 1, 3), b);
            b->Release();
        }
        brt->EndDraw();
        ID2D1Bitmap* bmp = nullptr;
        if (SUCCEEDED(brt->GetBitmap(&bmp))) {
            rt_->CreateBitmapBrush(bmp,
                                   D2D1::BitmapBrushProperties(D2D1_EXTEND_MODE_WRAP, D2D1_EXTEND_MODE_WRAP,
                                                               D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR),
                                   &scan_);
            bmp->Release();
        }
        brt->Release();
    }

    // Vignette: dark corners like an old CRT.
    D2D1_GRADIENT_STOP stops[2] = { { 0.55f, D2D1::ColorF(0, 0, 0, 0) }, { 1.0f, D2D1::ColorF(0, 0, 0, 0.72f) } };
    ID2D1GradientStopCollection* coll = nullptr;
    if (SUCCEEDED(rt_->CreateGradientStopCollection(stops, 2, &coll))) {
        rt_->CreateRadialGradientBrush(D2D1::RadialGradientBrushProperties(D2D1::Point2F(W_ / 2, H_ / 2),
                                                                           D2D1::Point2F(0, 0), W_ * 0.72f,
                                                                           H_ * 0.75f),
                                       coll, &vignette_);
        coll->Release();
    }

    if (!layoutValid_) {
        CreateTextFormats();
        InitBackground();
        layoutValid_ = true;
    }
    return true;
}

void NerdView::DiscardDeviceResources()
{
    SafeRelease(vignette_);
    SafeRelease(scan_);
    SafeRelease(hidden_);
    SafeRelease(brush_);
    SafeRelease(rt_);
}

void NerdView::OnResize()
{
    for (auto& c : cards_) c.Release();
    DiscardDeviceResources();
    layoutValid_ = false;
}

void NerdView::ReleaseTextFormats()
{
    SafeRelease(fmtTerm_);
    SafeRelease(fmtLong_);
    SafeRelease(fmtText_);
    SafeRelease(fmtSmall_);
    SafeRelease(fmtTiny_);
    SafeRelease(fmtHuge_);
}

void NerdView::CreateTextFormats()
{
    ReleaseTextFormats();
    const Settings& s = g_ctx->settings;
    float h = H_;
    szTerm_ = h * (0.055f + s.termSize * 0.011f);
    if (cards_.size() > 1) szTerm_ *= 0.78f;
    if (preview_) szTerm_ = h * 0.24f;   // the preview window is tiny: make the term the star
    szText_ = std::max(h * 0.025f, preview_ ? 1.0f : 12.0f);
    szLong_ = std::max(szTerm_ * 0.28f, szText_ * 1.15f);
    szSmall_ = std::max(h * 0.0165f, preview_ ? 1.0f : 11.0f);
    szTiny_ = std::max(h * 0.0145f, preview_ ? 1.0f : 10.0f);
    szHuge_ = h * 0.22f;

    const wchar_t* font = s.fontName.c_str();
    IDWriteFactory* dw = g_ctx->dw;
    auto make = [&](float size, DWRITE_FONT_WEIGHT weight, IDWriteTextFormat** out) {
        if (FAILED(dw->CreateTextFormat(font, nullptr, weight, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                                        size, L"en-us", out)))
            dw->CreateTextFormat(L"Consolas", nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
                                 DWRITE_FONT_STRETCH_NORMAL, size, L"en-us", out);
    };
    make(szTerm_, DWRITE_FONT_WEIGHT_BOLD, &fmtTerm_);
    make(szLong_, DWRITE_FONT_WEIGHT_SEMI_BOLD, &fmtLong_);
    make(szText_, DWRITE_FONT_WEIGHT_NORMAL, &fmtText_);
    make(szSmall_, DWRITE_FONT_WEIGHT_NORMAL, &fmtSmall_);
    make(szTiny_, DWRITE_FONT_WEIGHT_NORMAL, &fmtTiny_);
    make(szHuge_, DWRITE_FONT_WEIGHT_NORMAL, &fmtHuge_);

    IDWriteTextLayout* l = MakeLayout(L"0000000000", fmtTiny_);
    D2D1_SIZE_F m = Measure(l);
    SafeRelease(l);
    tinyCharW_ = m.width / 10.0f;
    tinyLineH_ = m.height;
}

IDWriteTextLayout* NerdView::MakeLayout(const std::wstring& s, IDWriteTextFormat* f, float maxW, bool wrap)
{
    IDWriteTextLayout* l = nullptr;
    if (!f) return nullptr;
    if (FAILED(g_ctx->dw->CreateTextLayout(s.c_str(), static_cast<UINT32>(s.size()), f, maxW, 100000.0f, &l)))
        return nullptr;
    l->SetWordWrapping(wrap ? DWRITE_WORD_WRAPPING_WRAP : DWRITE_WORD_WRAPPING_NO_WRAP);
    return l;
}

D2D1_SIZE_F NerdView::Measure(IDWriteTextLayout* l)
{
    DWRITE_TEXT_METRICS m{};
    if (!l || FAILED(l->GetMetrics(&m))) return D2D1::SizeF(0, 0);
    return D2D1::SizeF(m.widthIncludingTrailingWhitespace, m.height);
}

float NerdView::DrawTextAt(const std::wstring& s, IDWriteTextFormat* f, float x, float y, const D2D1_COLOR_F& c)
{
    IDWriteTextLayout* l = MakeLayout(s, f);
    if (!l) return 0;
    float w = Measure(l).width;
    SetColor(c);
    rt_->DrawTextLayout(D2D1::Point2F(x, y), l, brush_);
    l->Release();
    return w;
}

// ---------------------------------------------------------------------------------------------------------------
// Frame

void NerdView::Frame(double t, double dt)
{
    if (!CreateDeviceResources()) return;
    if (firstT_ < 0) firstT_ = t;
    const Settings& s = g_ctx->settings;
    pal_ = s.GetPalette(t);

    UpdateCards(t);
    if (!preview_) UpdateEggs(t);
    UpdateParticles(t, dt);

    rt_->BeginDraw();
    rt_->SetTransform(D2D1::Matrix3x2F::Identity());
    rt_->Clear(pal_.bg);

    if (egg_.type == EGG_BSOD) {
        DrawBsod(t);
    } else {
        DrawBackground(t, dt);
        for (auto& c : cards_)
            if (c.active) DrawCard(c, t);
        if (egg_.type != EGG_NONE) DrawEgg(t, dt);

        // particles (confetti and snow)
        for (const auto& p : snow_) {
            SetColor(WithAlpha(D2D1::ColorF(1, 1, 1), 0.75f * Clamp01(p.life)));
            rt_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(p.x, p.y), p.size, p.size), brush_);
        }
        for (const auto& p : confetti_) {
            SetColor(WithAlpha(p.c, Clamp01(p.life)));
            rt_->SetTransform(D2D1::Matrix3x2F::Rotation(p.rot, D2D1::Point2F(p.x, p.y)));
            rt_->FillRectangle(D2D1::RectF(p.x - p.size, p.y - p.size * 0.45f, p.x + p.size, p.y + p.size * 0.45f),
                               brush_);
        }
        rt_->SetTransform(D2D1::Matrix3x2F::Identity());

        if (!preview_ && s.statusBar) DrawStatusBar(t);
    }
    if (!preview_) DrawOverlays();

    HRESULT hr = rt_->EndDraw();
    if (hr == static_cast<HRESULT>(D2DERR_RECREATE_TARGET)) {
        DiscardDeviceResources();
    }
}

// ---------------------------------------------------------------------------------------------------------------
// Cards

void NerdView::UpdateCards(double t)
{
    for (size_t i = 0; i < cards_.size(); ++i) {
        Card& c = cards_[i];
        if (c.active && t - c.start > c.Total()) {
            c.Release();
            nextStart_[i] = t + 0.35;
        }
        if (!c.active && t >= nextStart_[i] && layoutValid_) StartCard(static_cast<int>(i), t);
    }
}

void NerdView::StartCard(int slot, double t)
{
    Card& c = cards_[slot];
    c.Release();
    const Settings& s = g_ctx->settings;
    int seq = seq_[slot]++;

    // Pick the term (or a special card).
    std::wstring groupName;
    int termIndex = 0;
    const DateEvent& ev = g_ctx->dateEvent;
    if (ev.id != EVT_NONE && slot == 0 && seq % 15 == 0) {
        c.term.term = ev.title;
        c.term.longForm = ev.longForm;
        c.term.text = ev.text;
        groupName = L"Today";
        termIndex = 0xDA7E;
    } else if (const Term* term = g_ctx->GetTerm(slot, seq)) {
        c.term = *term;
        groupName = g_ctx->db.groups[term->group].name;
        termIndex = static_cast<int>(term - g_ctx->db.terms.data());
    } else {
        c.term.term = L"No topics enabled";
        c.term.longForm = L"PEBKAC detected";
        c.term.text = L"Enable at least one topic in the settings, or add some custom terms. Then try again.";
        groupName = L"System";
        termIndex = 0xBAD;
    }
    c.tag = L"[ " + ToUpper(groupName) + L" ]";
    c.idHex = Format(L"#0x%04X", termIndex & 0xFFFF);
    c.prompt = std::wstring(kPrompts[RandInt(0, _countof(kPrompts) - 1)]) + c.term.term;
    if (c.prompt.compare(0, 6, L"READY.") == 0) c.prompt += L"\",8,1";   // C64 style

    c.fx = FX_NONE;
    if (s.EggOn(EGGBIT_TERMS)) {
        const std::wstring& k = c.term.term;
        if (k == L"418") c.fx = FX_TEAPOT;
        else if (k == L"<blink>") c.fx = FX_BLINK;
        else if (k == L"<marquee>") c.fx = FX_MARQUEE;
        else if (k == L"404") c.fx = FX_NOTFOUND;
        else if (k == L"Segmentation fault" || k == L"Kernel panic" || k == L"BSOD" || k == L"SIGSEGV" ||
                 k == L"General protection fault")
            c.fx = FX_SHAKE;
    }

    // Layout
    float maxW = W_ * (cards_.size() > 1 ? 0.46f : 0.78f);
    IDWriteTextLayout* termL = MakeLayout(c.term.term, fmtTerm_);
    D2D1_SIZE_F ts = Measure(termL);
    c.termFont = szTerm_;
    if (ts.width > maxW && ts.width > 0) {
        c.termFont = szTerm_ * maxW / ts.width;
        termL->SetFontSize(c.termFont, DWRITE_TEXT_RANGE{ 0, static_cast<UINT32>(c.term.term.size()) });
        ts = Measure(termL);
    }
    SafeRelease(termL);
    c.termW = ts.width;
    c.termH = ts.height;

    c.tagL = MakeLayout(c.tag, fmtSmall_);
    c.idL = MakeLayout(c.idHex, fmtSmall_);
    c.promptL = MakeLayout(c.prompt, fmtSmall_, maxW, true);
    D2D1_SIZE_F tagS = Measure(c.tagL), idS = Measure(c.idL);

    float wrapW = std::min(maxW, std::max(c.termW, W_ * (cards_.size() > 1 ? 0.30f : 0.42f)));
    if (!c.term.longForm.empty()) c.longL = MakeLayout(c.term.longForm, fmtLong_, wrapW, true);
    c.textL = MakeLayout(c.term.text, fmtText_, wrapW, true);
    D2D1_SIZE_F longS = Measure(c.longL), textS = Measure(c.textL), promptS = Measure(c.promptL);

    c.w = std::max({ c.termW, tagS.width + idS.width + szSmall_ * 2, longS.width, textS.width, promptS.width });
    c.yPrompt = tagS.height * 1.35f;
    c.yTerm = c.yPrompt + promptS.height * 1.15f;
    c.yLong = c.yTerm + c.termH * 1.02f + szSmall_ * 0.4f;
    c.yText = c.yLong + (c.longL ? longS.height + szText_ * 0.55f : 0);
    c.h = c.yText + textS.height;

    // Position: random, avoiding the other cards, the screen edges and the status bar.
    float margin = std::max(H_ * 0.05f, szSmall_ * 2);
    float bottom = H_ - margin - ((!preview_ && s.statusBar) ? StatusBarHeight() : 0);
    float teapotW = c.fx == FX_TEAPOT ? szSmall_ * 11 : 0;
    float xMax = std::max(margin, W_ - margin - c.w - teapotW);
    float yMax = std::max(margin, bottom - c.h);
    float bestScore = -1;
    for (int attempt = 0; attempt < 40; ++attempt) {
        float x = static_cast<float>(RandRange(margin, xMax + 0.01f));
        float y = static_cast<float>(RandRange(margin, yMax + 0.01f));
        float score = 1e9f;
        for (const auto& o : cards_) {
            if (&o == &c || !o.active) continue;
            float pad = szText_ * 2;
            float dx = std::max(0.0f, std::max(o.x - pad - (x + c.w), x - (o.x + o.w + pad)));
            float dy = std::max(0.0f, std::max(o.y - pad - (y + c.h), y - (o.y + o.h + pad)));
            float overlapX = std::min(x + c.w, o.x + o.w + pad) - std::max(x, o.x - pad);
            float overlapY = std::min(y + c.h, o.y + o.h + pad) - std::max(y, o.y - pad);
            float s2 = (overlapX > 0 && overlapY > 0) ? -overlapX * overlapY : dx + dy;
            score = std::min(score, s2);
        }
        if (score > bestScore) {
            bestScore = score;
            c.x = x;
            c.y = y;
        }
        if (score >= 1e9f || score > 0) break;
    }
    if (preview_) {   // in the tiny preview window: center it
        c.x = std::max(2.0f, (W_ - c.w) / 2);
        c.y = std::max(2.0f, (H_ - c.h) / 2);
    }

    // Timing
    double sf = SpeedFactor();
    c.tIntro = 0.7 / sf;
    c.tDecode = 0.9 / sf;
    c.tLong = c.term.longForm.size() / (45.0 * sf);
    c.tText = c.term.text.size() / (75.0 * sf);
    c.tHold = preview_ ? 3.0 : s.displaySeconds;
    c.tOut = 0.55;
    c.start = t;
    c.nextGlitch = t + RandRange(2.5, 7.0);
    c.glitchUntil = 0;
    c.active = true;
}

std::wstring NerdView::Scramble(const std::wstring& s, double progress, double t) const
{
    std::wstring r = s;
    size_t n = s.size();
    uint32_t tick = static_cast<uint32_t>(t * 18.0);
    for (size_t i = 0; i < n; ++i) {
        if (s[i] == L' ') continue;
        double ti = 0.12 + 0.88 * static_cast<double>(i) / std::max<size_t>(1, n);
        if (progress < ti)
            r[i] = kDecodeChars[Hash(tick, static_cast<uint32_t>(i) * 7919u + index_) % (_countof(kDecodeChars) - 1)];
    }
    return r;
}

void NerdView::PrepareCardFrame(Card& c, double t, CardFrame& f)
{
    double u = t - c.start;
    double a1 = c.tIntro, a2 = a1 + c.tDecode, a3 = a2 + c.tLong, a4 = a3 + c.tText, a5 = a4 + c.tHold;
    f.bracket = Clamp01(u / (c.tIntro * 0.8));
    f.promptChars = static_cast<int>(c.prompt.size() * Clamp01(u / (c.tIntro * 0.9)));
    f.longChars = static_cast<int>(c.term.longForm.size() * Clamp01((u - a2) / std::max(0.001, c.tLong)));
    f.textChars = static_cast<int>(c.term.text.size() * Clamp01((u - a3) / std::max(0.001, c.tText)));
    if (u < a1) f.caretTarget = 1;
    else if (u < a2) f.caretTarget = 0;
    else if (u < a3 && !c.term.longForm.empty()) f.caretTarget = 2;
    else f.caretTarget = 3;
    bool typing = u < a4;
    f.caretOn = typing || std::fmod(u, 1.0) < 0.5;
    if (u >= a5) f.caretOn = false;

    std::wstring shown;
    if (u >= a1) {
        f.showTerm = true;
        shown = u < a2 ? Scramble(c.term.term, (u - a1) / c.tDecode, t) : c.term.term;
    }
    bool hold = u >= a4 && u < a5;
    if (c.fx == FX_BLINK && hold && std::fmod(u - a4, 1.0) > 0.55) f.showTerm = false;
    if (c.fx == FX_NOTFOUND && hold && std::fmod(u - a4, 2.2) > 1.85) f.showTerm = false;
    if (c.fx == FX_MARQUEE && u >= a2) {
        double span = c.w + c.termW;
        f.marquee = static_cast<float>(c.w - std::fmod((u - a2) * W_ * 0.16, span));
    }
    f.teapot = c.fx == FX_TEAPOT && u >= a2;
    if (f.showTerm) {
        f.termL = MakeLayout(shown, fmtTerm_);
        if (f.termL) f.termL->SetFontSize(c.termFont, DWRITE_TEXT_RANGE{ 0, static_cast<UINT32>(shown.size()) });
    }
}

void NerdView::DrawTypedLayout(IDWriteTextLayout* l, int chars, float x, float y, const D2D1_COLOR_F& col)
{
    if (!l) return;
    DWRITE_TEXT_RANGE all{ 0, 0xFFFFFFFFu };
    l->SetDrawingEffect(hidden_, all);
    l->SetDrawingEffect(brush_, DWRITE_TEXT_RANGE{ 0, static_cast<UINT32>(chars) });
    SetColor(col);
    rt_->DrawTextLayout(D2D1::Point2F(x, y), l, brush_);
}

void NerdView::DrawCaret(IDWriteTextLayout* l, int chars, float x, float y, float fontSize, const D2D1_COLOR_F& col)
{
    if (!l) return;
    FLOAT cx = 0, cy = 0;
    DWRITE_HIT_TEST_METRICS m{};
    if (chars > 0) l->HitTestTextPosition(chars - 1, TRUE, &cx, &cy, &m);
    else l->HitTestTextPosition(0, FALSE, &cx, &cy, &m);
    float w = fontSize * 0.55f;
    SetColor(col);
    rt_->FillRectangle(D2D1::RectF(x + cx + fontSize * 0.08f, y + cy + m.height * 0.12f,
                                   x + cx + fontSize * 0.08f + w, y + cy + m.height * 0.92f),
                       brush_);
}

void NerdView::DrawCardFrame(const Card& c, const CardFrame& f, float dx, float dy, float alpha,
                             const D2D1_COLOR_F* ov, bool caret)
{
    float x = c.x + dx, y = c.y + dy;
    auto col = [&](const D2D1_COLOR_F& base, float a) { return WithAlpha(ov ? *ov : base, a * alpha); };

    // corner brackets
    float pad = szSmall_ * 0.9f;
    float len = std::max(szSmall_ * 1.8f, 4.0f) * f.bracket;
    float sw = std::max(1.0f, H_ / 540.0f);
    float l = x - pad, t = y - pad, r = x + c.w + pad, b = y + c.h + pad;
    if (bgType_ != BG_NONE && !ov) {   // dim the background behind the card for readability
        SetColor(WithAlpha(pal_.bg, 0.72f * alpha * f.bracket));
        rt_->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(l, t, r, b), pad * 0.5f, pad * 0.5f), brush_);
    }
    SetColor(col(pal_.accent, 0.85f));
    if (len > 0) {
        rt_->DrawLine(D2D1::Point2F(l, t), D2D1::Point2F(l + len, t), brush_, sw);
        rt_->DrawLine(D2D1::Point2F(l, t), D2D1::Point2F(l, t + len), brush_, sw);
        rt_->DrawLine(D2D1::Point2F(r, t), D2D1::Point2F(r - len, t), brush_, sw);
        rt_->DrawLine(D2D1::Point2F(r, t), D2D1::Point2F(r, t + len), brush_, sw);
        rt_->DrawLine(D2D1::Point2F(l, b), D2D1::Point2F(l + len, b), brush_, sw);
        rt_->DrawLine(D2D1::Point2F(l, b), D2D1::Point2F(l, b - len), brush_, sw);
        rt_->DrawLine(D2D1::Point2F(r, b), D2D1::Point2F(r - len, b), brush_, sw);
        rt_->DrawLine(D2D1::Point2F(r, b), D2D1::Point2F(r, b - len), brush_, sw);
    }

    // tag + id
    if (f.bracket > 0.2f) {
        SetColor(col(pal_.accent, 1.0f));
        if (c.tagL) {
            c.tagL->SetDrawingEffect(brush_, DWRITE_TEXT_RANGE{ 0, 0xFFFFFFFFu });
            rt_->DrawTextLayout(D2D1::Point2F(x, y), c.tagL, brush_);
        }
        if (c.idL) {
            float idw = Measure(c.idL).width;
            SetColor(col(pal_.dim, 1.0f));
            c.idL->SetDrawingEffect(brush_, DWRITE_TEXT_RANGE{ 0, 0xFFFFFFFFu });
            rt_->DrawTextLayout(D2D1::Point2F(x + c.w - idw, y), c.idL, brush_);
        }
    }

    // prompt
    D2D1_COLOR_F promptCol = ColorLerp(pal_.dim, pal_.accent, 0.6f);
    DrawTypedLayout(c.promptL, f.promptChars, x, y + c.yPrompt, col(promptCol, 0.9f));

    // term (with phosphor glow)
    if (f.termL) {
        float tx = x + f.marquee;
        bool clip = c.fx == FX_MARQUEE;
        if (clip) rt_->PushAxisAlignedClip(D2D1::RectF(x, y + c.yTerm, x + c.w, y + c.yTerm + c.termH),
                                           D2D1_ANTIALIAS_MODE_ALIASED);
        if (!ov && !preview_) {
            float g = std::max(1.5f, c.termFont * 0.025f);
            const float offs[4][2] = { { -g, 0 }, { g, 0 }, { 0, -g }, { 0, g } };
            SetColor(WithAlpha(pal_.term, 0.16f * alpha));
            for (auto& o : offs) rt_->DrawTextLayout(D2D1::Point2F(tx + o[0], y + c.yTerm + o[1]), f.termL, brush_);
        }
        SetColor(col(pal_.term, 1.0f));
        rt_->DrawTextLayout(D2D1::Point2F(tx, y + c.yTerm), f.termL, brush_);
        if (clip) rt_->PopAxisAlignedClip();
    }

    // separator line
    if (f.showTerm || f.longChars > 0 || f.textChars > 0) {
        float sepY = c.yLong - szSmall_ * 0.3f;
        SetColor(col(pal_.dim, 0.9f));
        rt_->DrawLine(D2D1::Point2F(x, y + sepY), D2D1::Point2F(x + std::min(c.w, c.termW), y + sepY), brush_, sw);
    }

    DrawTypedLayout(c.longL, f.longChars, x, y + c.yLong, col(pal_.text, 1.0f));
    DrawTypedLayout(c.textL, f.textChars, x, y + c.yText, col(pal_.text, 0.82f));

    if (f.teapot) {
        IDWriteTextLayout* tl = MakeLayout(kTeapot, fmtSmall_);
        if (tl) {
            SetColor(col(pal_.accent, 0.9f));
            float px = x + c.w + szSmall_ * 1.5f;
            if (px + szSmall_ * 10 > W_) px = std::max(0.0f, x - szSmall_ * 11);
            rt_->DrawTextLayout(D2D1::Point2F(px, y + c.yTerm), tl, brush_);
            tl->Release();
        }
    }

    if (caret && f.caretOn) {
        D2D1_COLOR_F cc = col(pal_.term, 0.9f);
        if (f.caretTarget == 1) DrawCaret(c.promptL, f.promptChars, x, y + c.yPrompt, szSmall_, cc);
        else if (f.caretTarget == 2) DrawCaret(c.longL, f.longChars, x, y + c.yLong, szLong_, cc);
        else if (f.caretTarget == 3) DrawCaret(c.textL, f.textChars, x, y + c.yText, szText_, cc);
    }
}

void NerdView::DrawCard(Card& c, double t)
{
    const Settings& s = g_ctx->settings;
    double u = t - c.start;
    double holdEnd = c.Total() - c.tOut;
    double holdStart = holdEnd - c.tHold;
    CardFrame f;
    PrepareCardFrame(c, t, f);

    float dx = 0, dy = 0;
    if (c.fx == FX_SHAKE && u > c.tIntro && u < holdEnd) {
        float amp = szText_ * 0.25f;
        dx = static_cast<float>(RandRange(-amp, amp));
        dy = static_cast<float>(RandRange(-amp, amp));
    }

    bool micro = false;
    if (s.glitch && !preview_ && u > holdStart && u < holdEnd) {
        if (t >= c.nextGlitch) {
            c.glitchUntil = t + RandRange(0.06, 0.16);
            c.nextGlitch = t + RandRange(3.0, 9.0);
        }
        micro = t < c.glitchUntil;
    }

    if (u >= holdEnd || micro) {
        float p = micro ? 0.25f : Clamp01((u - holdEnd) / c.tOut);
        float alpha = micro ? 1.0f : 1.0f - p;
        if (!s.glitch || preview_) {
            DrawCardFrame(c, f, dx, dy, alpha, nullptr, false);
        } else {
            float amp = szText_ * (0.6f + p * 3.5f);
            D2D1_COLOR_F red = D2D1::ColorF(1.0f, 0.1f, 0.25f), cyan = D2D1::ColorF(0.1f, 0.95f, 1.0f);
            DrawCardFrame(c, f, dx - amp * 0.35f, dy, alpha * 0.45f, &red, false);
            DrawCardFrame(c, f, dx + amp * 0.35f, dy, alpha * 0.45f, &cyan, false);
            float pad = szSmall_ * 1.2f;
            float top = c.y - pad, bottom = c.y + c.h + pad;
            int strips = 7;
            for (int i = 0; i < strips; ++i) {
                float y0 = top + (bottom - top) * i / strips, y1 = top + (bottom - top) * (i + 1) / strips;
                rt_->PushAxisAlignedClip(D2D1::RectF(0, y0, W_, y1), D2D1_ANTIALIAS_MODE_ALIASED);
                DrawCardFrame(c, f, dx + static_cast<float>(RandRange(-amp, amp)), dy, alpha, nullptr, false);
                rt_->PopAxisAlignedClip();
            }
        }
    } else {
        DrawCardFrame(c, f, dx, dy, 1.0f, nullptr, true);
    }
    SafeRelease(f.termL);
}

// ---------------------------------------------------------------------------------------------------------------
// Background effects

void NerdView::InitBackground()
{
    stars_.clear();
    hex_.clear();
    nodes_.clear();
    packets_.clear();
    snow_.clear();

    int nStars = preview_ ? 60 : 260;
    for (int i = 0; i < nStars; ++i)
        stars_.push_back({ static_cast<float>(RandRange(-1, 1)), static_cast<float>(RandRange(-1, 1)),
                           static_cast<float>(RandRange(0.05, 1.0)), 0, 0, false });

    if (tinyCharW_ > 0) {
        float colW = tinyCharW_ * 80;
        int cols = std::max(1, static_cast<int>(W_ / colW));
        int rows = static_cast<int>(H_ / std::max(1.0f, tinyLineH_)) + 3;
        for (int i = 0; i < cols; ++i) {
            HexCol col;
            col.addr = static_cast<uint32_t>(RandInt(0, 0xFFFF)) << 8;
            col.speed = static_cast<float>(RandRange(0.6, 1.4));
            for (int r = 0; r < rows; ++r) col.lines.push_back(HexLine(col));
            hex_.push_back(col);
        }
    }

    int nNodes = preview_ ? 10 : 30;
    for (int i = 0; i < nNodes; ++i) {
        float sp = H_ * 0.02f;
        nodes_.push_back({ static_cast<float>(RandRange(0, W_)), static_cast<float>(RandRange(0, H_)),
                           static_cast<float>(RandRange(-sp, sp)), static_cast<float>(RandRange(-sp, sp)), -10 });
    }
}

std::wstring NerdView::HexLine(HexCol& col)
{
    unsigned char bytes[16];
    for (auto& b : bytes) b = static_cast<unsigned char>(RandInt(0, 255));
    if (g_ctx->settings.EggOn(EGGBIT_HEX) && Rand01() < 0.15) {
        const wchar_t* w = kHexWords[RandInt(0, _countof(kHexWords) - 1)];
        size_t len = wcslen(w);
        size_t at = static_cast<size_t>(RandInt(0, static_cast<int>(16 - std::min<size_t>(len, 16))));
        for (size_t i = 0; i < len && at + i < 16; ++i) bytes[at + i] = static_cast<unsigned char>(w[i]);
    }
    std::wstring line = Format(L"%08X  ", col.addr);
    col.addr += 16;
    std::wstring ascii;
    for (int i = 0; i < 16; ++i) {
        line += Format(L"%02X ", bytes[i]);
        if (i == 7) line += L' ';
        ascii += (bytes[i] >= 32 && bytes[i] < 127) ? static_cast<wchar_t>(bytes[i]) : L'.';
    }
    return line + L" |" + ascii + L"|";
}

void NerdView::DrawBackground(double t, double dt)
{
    switch (bgType_) {
    case BG_STARFIELD: DrawStarfield(dt); break;
    case BG_HEXDUMP: DrawHexDump(dt); break;
    case BG_RETROGRID: DrawRetroGrid(t); break;
    case BG_NETWORK: DrawNetwork(t, dt); break;
    default: break;
    }
}

void NerdView::DrawStarfield(double dt)
{
    float cx = W_ / 2, cy = H_ / 2;
    float speed = static_cast<float>(0.12 * SpeedFactor() * dt);
    float scale = std::max(W_, H_) * 0.5f;
    float sw = std::max(1.0f, H_ / 700.0f);
    for (auto& s : stars_) {
        s.z -= speed;
        if (s.z <= 0.02f) {
            s = { static_cast<float>(RandRange(-1, 1)), static_cast<float>(RandRange(-1, 1)), 1.0f, 0, 0, false };
            continue;
        }
        float sx = cx + s.x / s.z * scale * 0.5f, sy = cy + s.y / s.z * scale * 0.5f;
        if (sx < -50 || sx > W_ + 50 || sy < -50 || sy > H_ + 50) {
            s = { static_cast<float>(RandRange(-1, 1)), static_cast<float>(RandRange(-1, 1)), 1.0f, 0, 0, false };
            continue;
        }
        float bright = 1.0f - s.z;
        D2D1_COLOR_F c = ColorLerp(pal_.dim, pal_.accent, bright);
        SetColor(WithAlpha(c, 0.35f + 0.65f * bright));
        if (s.prev) rt_->DrawLine(D2D1::Point2F(s.px, s.py), D2D1::Point2F(sx, sy), brush_, sw * (0.5f + bright * 2));
        else rt_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(sx, sy), sw, sw), brush_);
        s.px = sx;
        s.py = sy;
        s.prev = true;
    }
}

void NerdView::DrawHexDump(double dt)
{
    if (hex_.empty()) return;
    float colW = tinyCharW_ * 80;
    float x0 = (W_ - colW * hex_.size()) / 2 + tinyCharW_;
    float speed = static_cast<float>(tinyLineH_ * 1.6 * SpeedFactor() * dt);
    for (size_t i = 0; i < hex_.size(); ++i) {
        HexCol& col = hex_[i];
        col.offset += speed * col.speed;
        while (col.offset >= tinyLineH_ && tinyLineH_ > 0) {
            col.offset -= tinyLineH_;
            col.lines.erase(col.lines.begin());
            col.lines.push_back(HexLine(col));
            col.dirty = true;
        }
        if (col.dirty) {
            col.joined.clear();
            for (const auto& l : col.lines) col.joined += l + L"\n";
            col.dirty = false;
        }
        IDWriteTextLayout* l = MakeLayout(col.joined, fmtTiny_);
        if (!l) continue;
        SetColor(WithAlpha(ColorLerp(pal_.dim, pal_.accent, 0.15f), 0.38f));
        rt_->DrawTextLayout(D2D1::Point2F(x0 + colW * i, -col.offset), l, brush_);
        l->Release();
    }
}

void NerdView::DrawRetroGrid(double t)
{
    float horizon = H_ * 0.58f, cx = W_ / 2;
    float sw = std::max(1.0f, H_ / 600.0f);

    // Sun made of horizontal bars, with the classic stripes in its lower half.
    float R = H_ * 0.2f, sunCy = horizon - R * 0.35f;
    int bars = 64;
    for (int i = 0; i < bars; ++i) {
        float y0 = sunCy - R + 2 * R * i / bars, y1 = sunCy - R + 2 * R * (i + 1) / bars;
        float rel = (i + 0.5f) / bars;
        if (rel > 0.45f) {
            int gap = std::min(4, 1 + static_cast<int>((rel - 0.45f) * 8));   // stripes get thicker downwards
            if ((i % 6) < gap) continue;
        }
        float dyc = (y0 + y1) / 2 - sunCy;
        float hw = std::sqrt(std::max(0.0f, R * R - dyc * dyc));
        SetColor(WithAlpha(ColorLerp(pal_.term, pal_.accent, rel), 0.55f));
        rt_->FillRectangle(D2D1::RectF(cx - hw, y0, cx + hw, y1 + 0.5f), brush_);
    }
    SetColor(pal_.bg);
    rt_->FillRectangle(D2D1::RectF(0, horizon, W_, H_), brush_);

    // Horizontal lines rushing towards the viewer
    int lines = 18;
    double phase = std::fmod(t * 0.35 * SpeedFactor(), 1.0);
    for (int k = 0; k < lines; ++k) {
        float z = static_cast<float>((k + phase) / lines);
        float y = horizon + (H_ - horizon) * z * z * z;
        SetColor(WithAlpha(pal_.accent, 0.15f + 0.7f * z));
        rt_->DrawLine(D2D1::Point2F(0, y), D2D1::Point2F(W_, y), brush_, sw * (0.5f + z * 1.5f));
    }
    // Lines converging to the vanishing point
    int vlines = 24;
    for (int i = -vlines; i <= vlines; ++i) {
        float bx = cx + i * W_ * 0.09f;
        SetColor(WithAlpha(pal_.accent, 0.45f));
        rt_->DrawLine(D2D1::Point2F(cx + i * W_ * 0.006f, horizon), D2D1::Point2F(bx, H_), brush_, sw);
    }
    SetColor(WithAlpha(pal_.term, 0.8f));
    rt_->DrawLine(D2D1::Point2F(0, horizon), D2D1::Point2F(W_, horizon), brush_, sw * 1.5f);
}

void NerdView::DrawNetwork(double t, double dt)
{
    float maxD = std::max(W_, H_) * 0.2f;
    float sw = std::max(1.0f, H_ / 800.0f);
    for (auto& n : nodes_) {
        n.x += n.vx * static_cast<float>(dt);
        n.y += n.vy * static_cast<float>(dt);
        if (n.x < 0 || n.x > W_) n.vx = -n.vx;
        if (n.y < 0 || n.y > H_) n.vy = -n.vy;
    }
    for (size_t i = 0; i < nodes_.size(); ++i)
        for (size_t j = i + 1; j < nodes_.size(); ++j) {
            float dx = nodes_[i].x - nodes_[j].x, dy = nodes_[i].y - nodes_[j].y;
            float d = std::sqrt(dx * dx + dy * dy);
            if (d > maxD) continue;
            SetColor(WithAlpha(pal_.dim, 0.9f * (1 - d / maxD)));
            rt_->DrawLine(D2D1::Point2F(nodes_[i].x, nodes_[i].y), D2D1::Point2F(nodes_[j].x, nodes_[j].y), brush_,
                          sw);
        }
    // spawn packets
    if (packets_.size() < nodes_.size() / 2 && Rand01() < 0.08 * SpeedFactor()) {
        int a = RandInt(0, static_cast<int>(nodes_.size()) - 1);
        int best = -1;
        float bestD = maxD;
        for (size_t j = 0; j < nodes_.size(); ++j) {
            if (static_cast<int>(j) == a) continue;
            float dx = nodes_[a].x - nodes_[j].x, dy = nodes_[a].y - nodes_[j].y;
            float d = std::sqrt(dx * dx + dy * dy);
            if (d < bestD && Rand01() < 0.6) { bestD = d; best = static_cast<int>(j); }
        }
        if (best >= 0) packets_.push_back({ a, best, 0, static_cast<float>(RandRange(0.5, 1.2)) });
    }
    float ps = std::max(2.0f, H_ / 300.0f);
    for (size_t i = 0; i < packets_.size();) {
        Packet& p = packets_[i];
        p.p += p.speed * static_cast<float>(dt * SpeedFactor());
        if (p.p >= 1) {
            nodes_[p.b].ping = t;
            packets_.erase(packets_.begin() + i);
            continue;
        }
        float x = nodes_[p.a].x + (nodes_[p.b].x - nodes_[p.a].x) * p.p;
        float y = nodes_[p.a].y + (nodes_[p.b].y - nodes_[p.a].y) * p.p;
        SetColor(WithAlpha(pal_.term, 0.8f));
        rt_->FillRectangle(D2D1::RectF(x - ps, y - ps, x + ps, y + ps), brush_);
        ++i;
    }
    for (auto& n : nodes_) {
        SetColor(WithAlpha(pal_.accent, 0.7f));
        rt_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(n.x, n.y), ps * 0.9f, ps * 0.9f), brush_);
        double age = t - n.ping;
        if (age >= 0 && age < 1.0) {
            float r = static_cast<float>(ps + age * H_ * 0.04);
            SetColor(WithAlpha(pal_.accent, static_cast<float>(0.8 * (1 - age))));
            rt_->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(n.x, n.y), r, r), brush_, sw);
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------
// Status bar and overlays

float NerdView::StatusBarHeight() const
{
    return szSmall_ * 1.9f;
}

void NerdView::DrawStatusBar(double t)
{
    const Settings& s = g_ctx->settings;
    float h = StatusBarHeight();
    float y = H_ - h;
    SetColor(WithAlpha(pal_.bg, 0.85f));
    rt_->FillRectangle(D2D1::RectF(0, y, W_, H_), brush_);
    SetColor(WithAlpha(pal_.accent, 0.6f));
    rt_->DrawLine(D2D1::Point2F(0, y), D2D1::Point2F(W_, y), brush_, std::max(1.0f, H_ / 900.0f));
    float ty = y + (h - szSmall_ * 1.2f) / 2;
    float pad = szSmall_;

    std::wstring left = g_ctx->user + L"@" + g_ctx->host + L":~$ ccnerd --random";
    if (std::fmod(t, 1.0) < 0.5) left += L"\u2588";
    DrawTextAt(left, fmtSmall_, pad, ty, WithAlpha(pal_.accent, 0.9f));

    int up = static_cast<int>(t);
    int coffee = std::max(0, 100 - up / 36);   // runs dry after an hour
    time_t now = time(nullptr);
    long long y2038 = (2147483647LL - static_cast<long long>(now)) / 86400LL;
    std::wstring mid = Format(L"terms shown: %d  |  uptime %02d:%02d:%02d  |  coffee: %s  |  Y2038 in %lld days",
                              g_ctx->termsShown, up / 3600, (up / 60) % 60, up % 60,
                              coffee > 0 ? Format(L"%d%%", coffee).c_str() :
                                           (std::fmod(t, 1.0) < 0.5 ? L"EMPTY!" : L"      "),
                              y2038);
    IDWriteTextLayout* ml = MakeLayout(mid, fmtSmall_);
    float mw = Measure(ml).width;
    SafeRelease(ml);

    std::wstring right;
    SYSTEMTIME st;
    GetLocalTime(&st);
    auto bin = [](int v, int bits) {
        std::wstring r;
        for (int i = bits - 1; i >= 0; --i) r += (v >> i) & 1 ? L'1' : L'0';
        return r;
    };
    switch (s.clockMode) {
    case CLOCK_NORMAL: right = Format(L"%02d:%02d:%02d", st.wHour, st.wMinute, st.wSecond); break;
    case CLOCK_HEX: right = Format(L"0x%02X:0x%02X:0x%02X", st.wHour, st.wMinute, st.wSecond); break;
    case CLOCK_BINARY:
        right = bin(st.wHour, 5) + L":" + bin(st.wMinute, 6) + L":" + bin(st.wSecond, 6);
        break;
    case CLOCK_UNIX: right = Format(L"unix %lld", static_cast<long long>(now)); break;
    default: break;
    }
    float rw = 0;
    if (!right.empty()) {
        IDWriteTextLayout* rl = MakeLayout(right, fmtSmall_);
        rw = Measure(rl).width;
        SafeRelease(rl);
        DrawTextAt(right, fmtSmall_, W_ - pad - rw, ty, WithAlpha(pal_.term, 0.95f));
    }
    float mx = (W_ - mw) / 2;
    if (mx > pad + W_ * 0.22f && mx + mw < W_ - pad - rw - szSmall_)
        DrawTextAt(mid, fmtSmall_, mx, ty, WithAlpha(pal_.text, 0.65f));
}

void NerdView::DrawOverlays()
{
    const Settings& s = g_ctx->settings;
    if (s.scanlines && scan_) rt_->FillRectangle(D2D1::RectF(0, 0, W_, H_), scan_);
    if (s.vignette && vignette_) rt_->FillRectangle(D2D1::RectF(0, 0, W_, H_), vignette_);
}

void NerdView::SpawnConfetti(float x, float y, int count, float spread)
{
    for (int i = 0; i < count; ++i) {
        float a = static_cast<float>(RandRange(0, 6.2831853));
        float v = static_cast<float>(RandRange(0.2, 1.0)) * spread;
        Particle p;
        p.x = x;
        p.y = y;
        p.vx = std::cos(a) * v;
        p.vy = std::sin(a) * v - spread * 0.4f;
        p.rot = static_cast<float>(RandRange(0, 360));
        p.vr = static_cast<float>(RandRange(-200, 200));
        p.size = static_cast<float>(RandRange(0.4, 1.0)) * std::max(2.0f, H_ * 0.006f);
        p.life = static_cast<float>(RandRange(2.0, 4.0));
        p.c = ColorHSV(static_cast<float>(Rand01()), 0.8f, 1.0f);
        confetti_.push_back(p);
    }
}

void NerdView::UpdateParticles(double t, double dt)
{
    const Settings& s = g_ctx->settings;
    const DateEvent& ev = g_ctx->dateEvent;
    float fdt = static_cast<float>(dt);

    // Snow on Christmas
    if (ev.snow && !preview_) {
        float rate = W_ * 0.06f;
        int spawn = static_cast<int>(rate * fdt + Rand01());
        for (int i = 0; i < spawn && snow_.size() < 900; ++i) {
            Particle p{};
            p.x = static_cast<float>(RandRange(0, W_));
            p.y = -5;
            p.vx = static_cast<float>(RandRange(-H_ * 0.01, H_ * 0.01));
            p.vy = static_cast<float>(RandRange(H_ * 0.03, H_ * 0.08));
            p.size = static_cast<float>(RandRange(1.0, 3.0)) * std::max(1.0f, H_ / 1080.0f);
            p.life = 1;
            p.rot = static_cast<float>(RandRange(0, 6.28));
            snow_.push_back(p);
        }
    }
    for (size_t i = 0; i < snow_.size();) {
        Particle& p = snow_[i];
        p.rot += fdt;
        p.x += (p.vx + std::sin(p.rot) * H_ * 0.01f) * fdt;
        p.y += p.vy * fdt;
        if (p.y > H_ + 5) { snow_[i] = snow_.back(); snow_.pop_back(); continue; }
        ++i;
    }

    // Continuous confetti in party mode and on New Year's Eve
    // (about one small burst per second - calm enough to still read the terms)
    if (!preview_ && (s.theme == THEME_PARTY || ev.confetti) && Rand01() < 0.017) {
        SpawnConfetti(static_cast<float>(RandRange(W_ * 0.1, W_ * 0.9)), static_cast<float>(RandRange(0, H_ * 0.3)),
                      16, H_ * 0.2f);
    }
    for (size_t i = 0; i < confetti_.size();) {
        Particle& p = confetti_[i];
        p.vy += H_ * 0.2f * fdt;
        p.vy = std::min(p.vy, H_ * 0.1f);   // paper confetti flutters down slowly
        p.vx *= 1.0f - 0.8f * fdt;
        p.x += (p.vx + std::sin(p.rot * 0.0349f) * H_ * 0.015f) * fdt;   // gentle sway
        p.y += p.vy * fdt;
        p.rot += p.vr * fdt;
        p.life -= fdt * 0.3f;
        if (p.life <= 0 || p.y > H_ + 20) { confetti_[i] = confetti_.back(); confetti_.pop_back(); continue; }
        ++i;
    }
    (void)t;
}

// ---------------------------------------------------------------------------------------------------------------
// Easter eggs

void NerdView::UpdateEggs(double t)
{
    const Settings& s = g_ctx->settings;
    if (egg_.type != EGG_NONE && t - egg_.start > egg_.dur) egg_.type = EGG_NONE;

    if (!forcedEggDone_ && !g_ctx->forcedEgg.empty() && t - firstT_ > 1.5) {
        forcedEggDone_ = true;
        const std::wstring& e = g_ctx->forcedEgg;
        int type = EGG_NONE;
        if (e == L"bsod") type = EGG_BSOD;
        else if (e == L"guru") type = EGG_GURU;
        else if (e == L"logo") type = EGG_LOGO;
        else if (e == L"duck") type = EGG_DUCK;
        else if (e == L"ram") type = EGG_RAM;
        if (type != EGG_NONE && index_ == 0) StartEgg(type, t);
    }

    if (!s.easterEggs || egg_.type != EGG_NONE || t < nextEggAt_) return;
    nextEggAt_ = t + RandRange(120.0, 300.0);

    // Weighted pick among the enabled random events (logo and duck are the rarest).
    struct Choice { int type; uint32_t bit; int weight; };
    const Choice choices[] = { { EGG_BSOD, EGGBIT_BSOD, 3 }, { EGG_GURU, EGGBIT_GURU, 3 }, { EGG_RAM, EGGBIT_RAM, 3 },
                               { EGG_LOGO, EGGBIT_LOGO, 1 }, { EGG_DUCK, EGGBIT_DUCK, 1 } };
    int total = 0;
    for (const auto& c : choices)
        if (s.eggMask & c.bit) total += c.weight;
    if (total == 0) return;
    int roll = RandInt(0, total - 1);
    for (const auto& c : choices) {
        if (!(s.eggMask & c.bit)) continue;
        if (roll < c.weight) {
            StartEgg(c.type, t);
            break;
        }
        roll -= c.weight;
    }
}

void NerdView::StartEgg(int type, double t)
{
    egg_ = Egg();
    egg_.type = type;
    egg_.start = t;
    egg_.seed = static_cast<unsigned>(RandInt(1, 0x7FFFFFFF));
    switch (type) {
    case EGG_BSOD: egg_.dur = 9; break;
    case EGG_GURU: egg_.dur = 7; break;
    case EGG_LOGO: {
        egg_.dur = 45;
        float lw = W_ * 0.12f, lh = H_ * 0.1f;
        egg_.x = static_cast<float>(RandRange(0, W_ - lw));
        egg_.y = static_cast<float>(RandRange(0, H_ - lh));
        float v = std::max(W_, H_) * 0.1f;
        egg_.vx = Rand01() < 0.5 ? v : -v;
        egg_.vy = Rand01() < 0.5 ? v * 0.75f : -v * 0.75f;
        egg_.hue = static_cast<float>(Rand01());
        break;
    }
    case EGG_DUCK:
        egg_.dur = 20;
        egg_.line = kDuckLines[RandInt(0, _countof(kDuckLines) - 1)];
        break;
    case EGG_RAM: egg_.dur = 12; break;
    default: egg_.type = EGG_NONE; break;
    }
}

void NerdView::DrawEgg(double t, double dt)
{
    switch (egg_.type) {
    case EGG_GURU: DrawGuru(t); break;
    case EGG_LOGO: DrawLogo(t, dt); break;
    case EGG_DUCK: DrawDuck(t); break;
    case EGG_RAM: DrawRam(t); break;
    default: break;
    }
}

void NerdView::DrawBsod(double t)
{
    double u = t - egg_.start;
    rt_->Clear(ColorRGB(0x0A5FB4));
    D2D1_COLOR_F white = D2D1::ColorF(1, 1, 1);
    float x = W_ * 0.1f, y = H_ * 0.12f;
    DrawTextAt(L":(", fmtHuge_, x, y, white);
    y += szHuge_ * 1.35f;
    IDWriteTextLayout* l =
        MakeLayout(L"Your PC ran into a problem that it couldn't handle: too many acronyms. We're just collecting "
                   L"some nerd points, and then we'll restart the fun for you.",
                   fmtLong_, W_ * 0.72f, true);
    SetColor(white);
    if (l) {
        rt_->DrawTextLayout(D2D1::Point2F(x, y), l, brush_);
        y += Measure(l).height + szLong_ * 0.8f;
        l->Release();
    }
    int pct = std::min(100, static_cast<int>(u / (egg_.dur - 1.5) * 100));
    DrawTextAt(Format(L"%d%% complete", pct), fmtLong_, x, y, white);
    y += szLong_ * 2.2f;

    // fake QR code (not decodable - it's a joke, not a link)
    float q = H_ * 0.15f, cell = q / 21;
    SetColor(white);
    rt_->FillRectangle(D2D1::RectF(x, y, x + q, y + q), brush_);
    SetColor(ColorRGB(0x0A5FB4));
    for (int r = 0; r < 21; ++r)
        for (int c = 0; c < 21; ++c) {
            bool finder = (r < 7 && c < 7) || (r < 7 && c > 13) || (r > 13 && c < 7);
            bool dark;
            if (finder) {
                int rr = r % 14, cc = c % 14;
                if (rr > 6) rr -= 14;
                if (cc > 6) cc -= 14;
                int d = std::max(std::abs(rr - 3), std::abs(cc - 3));
                dark = (d == 3) || (d <= 1);
            } else {
                dark = (Hash(egg_.seed, r * 21 + c) & 1) != 0;
            }
            if (!dark) rt_->FillRectangle(D2D1::RectF(x + c * cell, y + r * cell, x + (c + 1) * cell,
                                                      y + (r + 1) * cell), brush_);
        }
    float tx = x + q + szText_ * 1.2f;
    DrawTextAt(L"Just kidding. This is a screen saver - your PC is fine. Probably.", fmtText_, tx, y, white);
    DrawTextAt(L"For more information about this issue, consult your local nerd.", fmtText_, tx,
               y + szText_ * 1.8f, white);
    DrawTextAt(L"Stop code: TOO_MANY_ACRONYMS", fmtText_, tx, y + szText_ * 4.2f, white);
    DrawTextAt(L"What failed: CCNerdScreenSaver.scr", fmtText_, tx, y + szText_ * 5.6f, white);
}

void NerdView::DrawGuru(double t)
{
    double u = t - egg_.start;
    float h = std::max(szText_ * 4.5f, H_ * 0.12f);
    SetColor(D2D1::ColorF(0, 0, 0));
    rt_->FillRectangle(D2D1::RectF(0, 0, W_, h), brush_);
    D2D1_COLOR_F red = ColorRGB(0xFF2020);
    if (std::fmod(u, 1.0) < 0.5) {
        float sw = std::max(3.0f, h * 0.06f);
        SetColor(red);
        rt_->DrawRectangle(D2D1::RectF(sw, sw, W_ - sw, h - sw), brush_, sw * 2);
    }
    std::wstring l1 = L"Software Failure.   Press left mouse button to continue.";
    std::wstring l2 = Format(L"Guru Meditation #%08X.%08X", 0x00000004u, 0x0000AAC0u ^ (egg_.seed & 0xF0));
    IDWriteTextLayout* a = MakeLayout(l1, fmtText_);
    IDWriteTextLayout* b = MakeLayout(l2, fmtText_);
    float aw = Measure(a).width, bw = Measure(b).width;
    SafeRelease(a);
    SafeRelease(b);
    DrawTextAt(l1, fmtText_, (W_ - aw) / 2, h * 0.5f - szText_ * 1.35f, red);
    DrawTextAt(l2, fmtText_, (W_ - bw) / 2, h * 0.5f + szText_ * 0.05f, red);
}

void NerdView::DrawLogo(double t, double dt)
{
    float lw = W_ * 0.12f, lh = H_ * 0.1f;
    float limitH = H_ - (g_ctx->settings.statusBar ? StatusBarHeight() : 0);
    egg_.x += egg_.vx * static_cast<float>(dt);
    egg_.y += egg_.vy * static_cast<float>(dt);
    bool bx = false, by = false;
    if (egg_.x < 0) { egg_.x = 0; egg_.vx = std::abs(egg_.vx); bx = true; }
    if (egg_.x + lw > W_) { egg_.x = W_ - lw; egg_.vx = -std::abs(egg_.vx); bx = true; }
    if (egg_.y < 0) { egg_.y = 0; egg_.vy = std::abs(egg_.vy); by = true; }
    if (egg_.y + lh > limitH) { egg_.y = limitH - lh; egg_.vy = -std::abs(egg_.vy); by = true; }
    if (bx) egg_.bounceX = t;
    if (by) egg_.bounceY = t;
    if (bx || by) egg_.hue += 0.17f;
    if ((bx || by) && std::abs(egg_.bounceX - egg_.bounceY) < 0.12 && t - egg_.cornerAt > 1.0) {
        egg_.cornerAt = t;
        SpawnConfetti(egg_.x + lw / 2, egg_.y + lh / 2, 160, H_ * 0.6f);
    }
    D2D1_COLOR_F c = ColorHSV(egg_.hue, 0.75f, 1.0f);
    D2D1_RECT_F r = D2D1::RectF(egg_.x, egg_.y, egg_.x + lw, egg_.y + lh);
    SetColor(WithAlpha(c, 0.9f));
    rt_->DrawRoundedRectangle(D2D1::RoundedRect(r, lh * 0.2f, lh * 0.2f), brush_, std::max(2.0f, lh * 0.05f));
    IDWriteTextLayout* l = MakeLayout(L"CC", fmtLong_);
    if (l) {
        l->SetFontSize(lh * 0.5f, DWRITE_TEXT_RANGE{ 0, 2 });
        l->SetFontWeight(DWRITE_FONT_WEIGHT_BLACK, DWRITE_TEXT_RANGE{ 0, 2 });
        D2D1_SIZE_F m = Measure(l);
        SetColor(c);
        rt_->DrawTextLayout(D2D1::Point2F(egg_.x + (lw - m.width) / 2, egg_.y + lh * 0.06f), l, brush_);
        l->Release();
    }
    IDWriteTextLayout* n = MakeLayout(L"N E R D", fmtSmall_);
    if (n) {
        D2D1_SIZE_F m = Measure(n);
        rt_->DrawTextLayout(D2D1::Point2F(egg_.x + (lw - m.width) / 2, egg_.y + lh * 0.66f), n, brush_);
        n->Release();
    }
    if (t - egg_.cornerAt < 3.0) {
        std::wstring msg = L"CORNER HIT!!!";
        IDWriteTextLayout* m = MakeLayout(msg, fmtTerm_);
        if (m) {
            D2D1_SIZE_F s = Measure(m);
            SetColor(ColorHSV(static_cast<float>(t * 2), 0.8f, 1.0f));
            rt_->DrawTextLayout(D2D1::Point2F((W_ - s.width) / 2, (H_ - s.height) / 2), m, brush_);
            m->Release();
        }
    }
}

void NerdView::DrawDuck(double t)
{
    double u = t - egg_.start;
    float s = H_ * 0.065f;
    float base = H_ - (g_ctx->settings.statusBar ? StatusBarHeight() : 0) - s * 0.9f;
    float x = static_cast<float>(-s * 2 + (W_ + s * 4) * (u / egg_.dur));
    float bob = static_cast<float>(std::sin(u * 9) * s * 0.07);
    float y = base + bob;
    D2D1_COLOR_F yellow = ColorRGB(0xFFD43B), orange = ColorRGB(0xFF8C1A), dark = ColorRGB(0xE0A800);
    SetColor(WithAlpha(D2D1::ColorF(0, 0, 0), 0.35f));
    rt_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, base + s * 0.62f), s * 1.0f, s * 0.12f), brush_);
    SetColor(yellow);
    rt_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, y), s * 1.05f, s * 0.62f), brush_);              // body
    rt_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x - s * 0.95f, y - s * 0.25f), s * 0.3f, s * 0.18f), brush_);  // tail
    rt_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x + s * 0.55f, y - s * 0.75f), s * 0.45f, s * 0.45f), brush_); // head
    SetColor(dark);
    rt_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x - s * 0.15f, y - s * 0.05f), s * 0.5f, s * 0.28f), brush_);  // wing
    SetColor(orange);
    rt_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x + s * 1.02f, y - s * 0.66f), s * 0.3f, s * 0.12f), brush_); // beak
    SetColor(D2D1::ColorF(0, 0, 0));
    rt_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x + s * 0.7f, y - s * 0.86f), s * 0.07f, s * 0.07f), brush_);  // eye
    // nerd glasses, of course
    float sw = std::max(1.5f, s * 0.05f);
    rt_->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(x + s * 0.7f, y - s * 0.86f), s * 0.17f, s * 0.14f), brush_, sw);
    rt_->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(x + s * 0.36f, y - s * 0.86f), s * 0.15f, s * 0.13f), brush_, sw);
    rt_->DrawLine(D2D1::Point2F(x + s * 0.51f, y - s * 0.88f), D2D1::Point2F(x + s * 0.53f, y - s * 0.88f), brush_, sw);

    // speech bubble
    if (u > 2.0 && u < egg_.dur - 3.0) {
        IDWriteTextLayout* l = MakeLayout(egg_.line, fmtText_);
        if (l) {
            D2D1_SIZE_F m = Measure(l);
            float pad = szText_ * 0.6f;
            float bx = x + s * 0.4f, by = y - s * 1.6f - m.height - pad * 2;
            if (bx + m.width + pad * 2 > W_) bx = W_ - m.width - pad * 2;
            D2D1_RECT_F r = D2D1::RectF(bx, by, bx + m.width + pad * 2, by + m.height + pad * 2);
            SetColor(WithAlpha(D2D1::ColorF(1, 1, 1), 0.92f));
            rt_->FillRoundedRectangle(D2D1::RoundedRect(r, pad, pad), brush_);
            rt_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x + s * 0.65f, by + m.height + pad * 2.4f), pad * 0.5f,
                                           pad * 0.5f), brush_);
            rt_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x + s * 0.6f, by + m.height + pad * 3.3f), pad * 0.3f,
                                           pad * 0.3f), brush_);
            SetColor(D2D1::ColorF(0.05f, 0.05f, 0.05f));
            rt_->DrawTextLayout(D2D1::Point2F(bx + pad, by + pad), l, brush_);
            l->Release();
        }
    }
}

void NerdView::DrawRam(double t)
{
    double u = t - egg_.start;
    float pw = W_ * 0.42f, ph = szText_ * 7.5f;
    float x = (W_ - pw) / 2, y = (H_ - ph) / 2;
    SetColor(WithAlpha(pal_.bg, 0.95f));
    rt_->FillRectangle(D2D1::RectF(x, y, x + pw, y + ph), brush_);
    SetColor(pal_.accent);
    float sw = std::max(1.5f, H_ / 600.0f);
    rt_->DrawRectangle(D2D1::RectF(x, y, x + pw, y + ph), brush_, sw);
    float pad = szText_;
    DrawTextAt(L"Downloading more RAM...", fmtText_, x + pad, y + pad, pal_.term);
    float progress = static_cast<float>(std::min(0.99, u / 5.0 * (1.0 - 0.3 * std::sin(u * 3) * 0.1)));
    float by = y + pad * 2.8f, bh = szText_ * 1.2f;
    SetColor(pal_.dim);
    rt_->DrawRectangle(D2D1::RectF(x + pad, by, x + pw - pad, by + bh), brush_, sw);
    SetColor(pal_.term);
    rt_->FillRectangle(D2D1::RectF(x + pad + sw * 2, by + sw * 2,
                                   x + pad + sw * 2 + (pw - pad * 2 - sw * 4) * progress, by + bh - sw * 2), brush_);
    std::wstring status;
    if (u < 5.0) status = Format(L"%d %%  -  %.1f GB of 16.0 GB", static_cast<int>(progress * 100), progress * 16.0);
    else if (u < 9.0) status = L"99 %  -  Estimated time remaining: 42 years";
    else status = L"ERROR 418: RAM is not downloadable. Nice try.";
    DrawTextAt(status, fmtText_, x + pad, by + bh + pad * 0.7f, u >= 9.0 ? ColorRGB(0xFF4040) : pal_.text);
}
