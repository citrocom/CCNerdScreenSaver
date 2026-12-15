// SPDX-License-Identifier: GPL-3.0-or-later
// CCNerdScreenSaver - Copyright (c) 2026 Markus Debus, CITRO Computer
// See LICENSE and NOTICE for details.
#pragma once

#include "common.h"
#include "settings.h"
#include "terms.h"

// One NerdView renders one window (one monitor, or the preview window).
class NerdView {
public:
    NerdView(HWND hwnd, int index, bool preview);
    ~NerdView();

    void Frame(double t, double dt);
    void OnResize();
    HWND Hwnd() const { return hwnd_; }

private:
    enum CardFx { FX_NONE = 0, FX_TEAPOT, FX_BLINK, FX_MARQUEE, FX_SHAKE, FX_NOTFOUND };
    enum EggType { EGG_NONE = 0, EGG_BSOD, EGG_GURU, EGG_LOGO, EGG_DUCK, EGG_RAM };

    struct Card {
        bool active = false;
        Term term;
        std::wstring tag, prompt, idHex;
        double start = 0;
        double tIntro = 0, tDecode = 0, tLong = 0, tText = 0, tHold = 0, tOut = 0;
        float x = 0, y = 0, w = 0, h = 0;
        float termFont = 0, termW = 0, termH = 0;
        float yPrompt = 0, yTerm = 0, yLong = 0, yText = 0;
        IDWriteTextLayout* tagL = nullptr;
        IDWriteTextLayout* idL = nullptr;
        IDWriteTextLayout* promptL = nullptr;
        IDWriteTextLayout* longL = nullptr;
        IDWriteTextLayout* textL = nullptr;
        int fx = FX_NONE;
        double nextGlitch = 0, glitchUntil = 0;
        void Release();
        double Total() const { return tIntro + tDecode + tLong + tText + tHold + tOut; }
    };

    struct CardFrame {
        IDWriteTextLayout* termL = nullptr;
        bool showTerm = false;
        int promptChars = 0, longChars = 0, textChars = 0;
        int caretTarget = 0;    // 0 none, 1 prompt, 2 long, 3 text
        bool caretOn = false;
        float bracket = 0;      // 0..1 growth of the corner brackets
        float marquee = 0;      // horizontal offset of the term (FX_MARQUEE)
        bool teapot = false;
    };

    struct Star { float x, y, z, px, py; bool prev; };
    struct HexCol {
        std::vector<std::wstring> lines;
        std::wstring joined;
        float offset = 0, speed = 0;
        uint32_t addr = 0;
        bool dirty = true;
    };
    struct Node { float x, y, vx, vy; double ping; };
    struct Packet { int a, b; float p, speed; };
    struct Particle { float x, y, vx, vy, rot, vr, size, life; D2D1_COLOR_F c; };
    struct Egg {
        int type = EGG_NONE;
        double start = 0, dur = 0;
        float x = 0, y = 0, vx = 0, vy = 0, hue = 0;
        double bounceX = -10, bounceY = -10, cornerAt = -100;
        std::wstring line;
        unsigned seed = 0;
    };

    // resources
    bool CreateDeviceResources();
    void DiscardDeviceResources();
    void CreateTextFormats();
    void ReleaseTextFormats();
    IDWriteTextLayout* MakeLayout(const std::wstring& s, IDWriteTextFormat* f, float maxW = 100000.0f,
                                  bool wrap = false);
    static D2D1_SIZE_F Measure(IDWriteTextLayout* l);
    float DrawTextAt(const std::wstring& s, IDWriteTextFormat* f, float x, float y, const D2D1_COLOR_F& c);
    void SetColor(const D2D1_COLOR_F& c) { brush_->SetColor(c); }

    // cards
    void UpdateCards(double t);
    void StartCard(int slot, double t);
    void PrepareCardFrame(Card& c, double t, CardFrame& f);
    void DrawCardFrame(const Card& c, const CardFrame& f, float dx, float dy, float alpha,
                       const D2D1_COLOR_F* overrideColor, bool caret);
    void DrawCard(Card& c, double t);
    void DrawTypedLayout(IDWriteTextLayout* l, int chars, float x, float y, const D2D1_COLOR_F& c);
    void DrawCaret(IDWriteTextLayout* l, int chars, float x, float y, float fontSize, const D2D1_COLOR_F& c);
    std::wstring Scramble(const std::wstring& s, double progress, double t) const;

    // background
    void InitBackground();
    void DrawBackground(double t, double dt);
    void DrawStarfield(double dt);
    void DrawHexDump(double dt);
    void DrawRetroGrid(double t);
    void DrawNetwork(double t, double dt);
    std::wstring HexLine(HexCol& col);

    // overlays
    void DrawStatusBar(double t);
    float StatusBarHeight() const;
    void DrawOverlays();
    void UpdateParticles(double t, double dt);
    void SpawnConfetti(float x, float y, int count, float spread);

    // easter eggs
    void UpdateEggs(double t);
    void StartEgg(int type, double t);
    void DrawEgg(double t, double dt);
    void DrawBsod(double t);
    void DrawGuru(double t);
    void DrawLogo(double t, double dt);
    void DrawDuck(double t);
    void DrawRam(double t);

    HWND hwnd_;
    int index_;
    bool preview_;
    float W_ = 0, H_ = 0;
    bool layoutValid_ = false;

    ID2D1HwndRenderTarget* rt_ = nullptr;
    ID2D1SolidColorBrush* brush_ = nullptr;
    ID2D1SolidColorBrush* hidden_ = nullptr;
    ID2D1BitmapBrush* scan_ = nullptr;
    ID2D1RadialGradientBrush* vignette_ = nullptr;

    IDWriteTextFormat* fmtTerm_ = nullptr;
    IDWriteTextFormat* fmtLong_ = nullptr;
    IDWriteTextFormat* fmtText_ = nullptr;
    IDWriteTextFormat* fmtSmall_ = nullptr;
    IDWriteTextFormat* fmtTiny_ = nullptr;
    IDWriteTextFormat* fmtHuge_ = nullptr;
    float szTerm_ = 0, szLong_ = 0, szText_ = 0, szSmall_ = 0, szTiny_ = 0, szHuge_ = 0;
    float tinyCharW_ = 0, tinyLineH_ = 0;

    Palette pal_{};
    int bgType_ = 0;

    std::vector<Card> cards_;
    std::vector<int> seq_;
    std::vector<double> nextStart_;

    std::vector<Star> stars_;
    std::vector<HexCol> hex_;
    std::vector<Node> nodes_;
    std::vector<Packet> packets_;

    Egg egg_;
    double nextEggAt_ = 0;
    bool forcedEggDone_ = false;
    std::vector<Particle> confetti_;
    std::vector<Particle> snow_;
    double firstT_ = -1;
};
