/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (FETTNAPF) */
/* Two tubes that glow with the load, and the curve of what LOW BUMP, AIR and CUT do. */
#include "FxCanvas.h"
using juce::Colour;

namespace
{
struct Pic : FxDisplay {
    float heat = 0, lev = 0, bump = 0, air = 0, cut = 20, fat = 0, iron = 0, shown = -1; int still = 0;
    bool advance(const fx::View &v) override
    {
        const float h = juce::jlimit(0.0f, 1.0f, v.meter(0) * 0.8f); heat += (h - heat) * (h > heat ? 0.25f : 0.05f); const float w = juce::jlimit(0.0f, 1.0f, v.meter(4)); lev += (w - lev) * (w > lev ? 0.6f : 0.15f);
        fat = v.value(0); const auto to = [](float &x, float y) { x += (y - x) * 0.3f; }; to(bump, v.value(4) * fat * 9); to(air, v.value(5) * fat * 9); to(iron, v.value(3) * fat); cut += (v.value(6) - cut) * 0.3f;
        const float s = heat * 60 + lev * 40 + bump + air * 1.3f + cut * 0.05f + iron * 5; still = std::abs(s - shown) < 0.01f ? still + 1 : 0; shown = s; return still < 3;
    }
    void draw(const fx::View &, const fx::Layer &layer) override
    {
        const float on = 0.45f + 0.55f * heat;
        layer([&](fx::Canvas &c) { juce::ColourGradient g(c.a.withMultipliedBrightness(0.10f + 0.30f * heat), c.A * 0.29f, 60, Colour(0xff060202), c.A * 0.29f + 74, 60, true); c.g.setGradientFill(g); c.g.fillAll(); }, 0);
        for (int i = 0; i < 2; i++) {
            const auto X = [i](fx::Canvas &c) { return c.A * (0.17f + 0.24f * (float)i); };
            layer([&](fx::Canvas &c) { const float x = X(c); juce::ColourGradient g(Colour(0xff0d0b0a), x - 8, 0, Colour(0xff080707), x + 8, 0, false); g.addColour(0.3, Colour(0xff36302b)); g.addColour(0.6, Colour(0xff1a1714)); c.g.setGradientFill(g); c.g.fillRect(juce::Rectangle<float>(x - 8, 36, 16, 44)); for (float y : {34.0f, 79.0f}) c.rect(x - 10, y, 20, 2.4f, Colour(0xff8c8276)); for (int k = 0; k < 6; k++) c.line(x - 8, 42 + (float)k * 6, x + 8, 42 + (float)k * 6, 0.35f, juce::Colours::black.withAlpha(0.6f)); }, 0);
            layer([&](fx::Canvas &c) { const float x = X(c); const auto h = c.a.interpolatedWith(juce::Colours::white, 0.15f + 0.5f * heat).withAlpha(on); for (float d : {-3.2f, 3.2f}) c.line(x + d, 37, x + d, 78, 1.1f, h); juce::Path p; p.startNewSubPath(x - 5, 83); p.lineTo(x - 2, 87); p.lineTo(x + 2, 83); p.lineTo(x + 5, 87); c.stroke(p, 1.3f, h); }, 0.5f + 1.2f * heat);
            layer([&](fx::Canvas &c) {
                const float x = X(c); juce::Path p; p.startNewSubPath(x - 13, 92); p.lineTo(x - 13, 34); p.cubicTo(x - 13, 18, x - 5, 17, x - 2.5f, 8); p.cubicTo(x - 1, 5, x + 1, 5, x + 2.5f, 8); p.cubicTo(x + 5, 17, x + 13, 18, x + 13, 34); p.lineTo(x + 13, 92); p.closeSubPath();
                const auto gl = c.a.interpolatedWith(juce::Colours::white, 0.5f); juce::ColourGradient g(gl.withAlpha(0.30f), x - 13, 0, gl.withAlpha(0.26f), x + 13, 0, false); g.addColour(0.16, gl.withAlpha(0.06f)); g.addColour(0.8, gl.withAlpha(0.05f)); c.g.setGradientFill(g); c.g.fillPath(p); c.stroke(p, 0.5f, gl.withAlpha(0.4f)); c.line(x - 9.5f, 36, x - 9.7f, 74, 0.8f, juce::Colours::white.withAlpha(0.25f));
                juce::ColourGradient b(Colour(0xff080808), x - 15, 0, Colour(0xff050505), x + 15, 0, false); b.addColour(0.35, Colour(0xff29241f)); c.g.setGradientFill(b); c.g.fillRect(juce::Rectangle<float>(x - 15, 90, 30, 10));
            }, 0);
        }
        const auto X0 = [](fx::Canvas &c) { return c.A * 0.58f; };
        layer([&](fx::Canvas &c) {
            const float x0 = X0(c), x1 = c.A - 8; for (int i = 0; i < 5; i++) c.line(x0, 30 + (float)i * 12.5f, x1, 30 + (float)i * 12.5f, 0.25f, c.a.withAlpha(0.35f));
            c.text("IRON + TUBE", x0, 17, 7.4f, c.a); const float dB = 24 * heat; c.text("DRIVE  " + juce::String(dB, 1) + " dB", x1 - 8, 17, 8.6f, c.hi, 1);
            const char *t[] = {"60", "250", "1k", "8k"}; const float f[] = {60, 250, 1000, 8000}; for (int i = 0; i < 4; i++) c.text(t[i], x0 + (x1 - x0) * std::log(f[i] / 25) / std::log(800.0f), 90, 6.4f, c.a, 0.5f);
        }, 0.35f);
        layer([&](fx::Canvas &c) {
            const float x0 = X0(c), x1 = c.A - 8; juce::Path p; const float bed = 8 * lev;
            for (int i = 0; i <= 140; i++) { const float t = (float)i / 140, f = 25 * std::pow(800.0f, t), o = std::log2(f / 75); float dB = bump * std::exp(-o * o * 0.75f) + air / (1 + std::pow(7500 / f, 2.4f)) + iron * 2.5f * std::exp(-std::pow(std::log2(f / 130), 2.0f) * 0.4f); if (cut > 21) dB -= 10 * std::log10(1 + std::pow(cut / f, 4.0f)); const float y = juce::jlimit(26.0f, 80.0f, 62 - bed - dB * 2.7f); i ? p.lineTo(x0 + (x1 - x0) * t, y) : p.startNewSubPath(x0, y); }
            juce::Path q(p); q.lineTo(x1, 80); q.lineTo(x0, 80); q.closeSubPath(); c.g.setGradientFill({c.a.withAlpha(0.5f), 0, 32, c.a.withAlpha(0.02f), 0, 80, false}); c.g.fillPath(q); c.stroke(p, 1.3f, c.hi);
        }, 0.9f);
    }
};
} // namespace
std::unique_ptr<FxDisplay> fxMakeDisplay() { return std::make_unique<Pic>(); }
