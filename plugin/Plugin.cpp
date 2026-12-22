/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (FETTNAPF) */
/* FETTNAPF: an input channel. A tube that leans to one side (even harmonics), a transformer that thickens the low end
 * and rounds the hits, a bump at 75 Hz, air at the top. FAT drives all of it together. The lowest octave only passes the
 * transformer, never the tube: a sub stays a sub. */
#include "FxCore.h"
using namespace fx;

enum { FAT, INPUT, TUBE, IRON, BUMP, AIR, CUT, OUTPUT };
const Spec &fxSpec()
{
    static const Spec s{
        "FETTNAPF", "FETTNAPF", "fettnapf", "INPUT CHANNEL", 0xffff4128u, 1, Lay::L4,
        {{"fat", "Fat", 0, 1, 0.4f}, {"input", "Input", -12, 24, 0, Unit::Db}, {"tube", "Tube", 0, 1, 0.4f}, {"iron", "Iron", 0, 1, 0.5f},
         {"bump", "Low Bump", 0, 1, 0.4f}, {"air", "Air", 0, 1, 0.3f}, {"cut", "Cut", 20, 300, 20, Unit::Hz, 90, nullptr, "OFF"}, {"output", "Output", -24, 12, 0, Unit::Db}},
        FAT, "FAT", {INPUT, TUBE, IRON, OUTPUT}, {INPUT, TUBE, IRON, BUMP, AIR, CUT, OUTPUT},
        {{"INIT", {}},
         {"BIG VOICE", {{FAT, 0.45f}, {TUBE, 0.55f}, {IRON, 0.3f}, {BUMP, 0.25f}, {AIR, 0.6f}, {CUT, 80}}},
         {"WIDE BASS", {{FAT, 0.65f}, {TUBE, 0.35f}, {IRON, 0.8f}, {BUMP, 0.55f}, {AIR, 0.1f}}},
         {"STEPPED RIGHT IN IT", {{FAT, 1}, {INPUT, 8}, {TUBE, 0.9f}, {IRON, 0.8f}, {BUMP, 0.6f}, {AIR, 0.5f}, {OUTPUT, -2}}}}};
    return s;
}
namespace
{
struct Fat : Engine {
    double sr = 48000; Biquad cut[2], bump[2], air[2], dc[2], de[2], em[2]; Split sp[2]; Over4 os[2]; Delay ld[2]; Smooth sIn, sOut, sT, sI; float c = -1, b = -1, a = -1, heat = 0, env = 0;
    int latency() const override { return Over4::latency; }
    void prepare(double r, int) override { sr = r; for (int i = 0; i < 2; i++) { sp[i].set(110, sr); dc[i].hp(8, 0.7071, sr); em[i].shelf(true, 3000, 5, sr); de[i].shelf(true, 3000, -5, sr); ld[i].prepare(Over4::latency); } for (auto *s : {&sIn, &sOut, &sT, &sI}) s->prepare(sr, 30); reset(); }
    void reset() override { for (int i = 0; i < 2; i++) { for (auto *f : {&cut[i], &bump[i], &air[i], &dc[i], &de[i], &em[i]}) f->reset(); os[i].reset(); sp[i].reset(); ld[i].reset(); } c = b = a = -1; heat = env = 0; for (auto *s : {&sIn, &sOut, &sT, &sI}) s->first = true; }
    void process(float *L, float *R, int n, const float *p, const Host &) override
    {
        const float f = p[FAT];
        if (p[CUT] != c) { c = p[CUT]; for (auto &q : cut) q.hp(c, 0.7071, sr); }
        const float wb = p[BUMP] * f * 9, wa = p[AIR] * f * 9;
        const bool first = b < -0.5f; const float step = first ? 99.0f : 60.0f * (float)n / (float)sr;      /* (dB: glides, 60 per second) */
        if (first) b = a = 0;
        if (wb != b || first) { b += clamp(wb - b, -step, step); for (auto &q : bump) q.peak(75, 0.8, b, sr); }
        if (wa != a || first) { a += clamp(wa - a, -step, step); for (auto &q : air) q.shelf(true, 9500, a, sr, 0.6); }
        const float kA = coef(8, sr), kR = coef(140, sr); float pk = 0, op = 0;
        for (int i = 0; i < n; i++) {
            const float in = db2lin(sIn(p[INPUT])), t = sT(p[TUBE] * f), ir = sI(p[IRON] * f), out = db2lin(sOut(p[OUTPUT] - 0.75f * p[INPUT] - 1.2f * f * (p[TUBE] + p[IRON])));
            float *io[2] = {L, R}; const float lev = std::max(std::fabs(L[i]), std::fabs(R[i])) * in; env = lev + (lev > env ? kA : kR) * (env - lev);
            /* the supply gives way a little under load */
            const float sag = 1 / (1 + 0.35f * t * env), dr = (0.4f + 3.2f * t) * sag, bias = 0.35f * t + 0.10f * std::min(1.0f, env) * t, tb = std::tanh(bias), sl = 1 / (dr * (1 - tb * tb));
            for (int k = 0; k < 2; k++) {
                float x = io[k][i] * in; if (c > 21) x = cut[k](x);
                float low, high; sp[k](x, low, high); const float rest = em[k](high);
                const float y = de[k](os[k](rest, [&](float v) { return (std::tanh(v * dr + bias) - tb) * sl; }));
                /* the core: slow waves saturate first; what it loses at the top of the wave comes back as its third harmonic */
                const float ld_ = ld[k](low), g = 0.5f + 2.2f * ir, l2 = fx::mix(ld_, std::tanh(ld_ * g) / g * (1 + 0.45f * ir), std::min(1.0f, 2 * ir));
                float o = dc[k](y + l2); if (b > 0.02f) o = bump[k](o); if (a > 0.02f) o = air[k](o);
                io[k][i] = o * out; op = std::max(op, std::fabs(io[k][i]));
            }
            pk = std::max(pk, env * dr);
        }
        heat = pk; m[0] = heat; m[1] = op; m[2] = b; m[3] = a; m[4] = env * (0.5f + 2.2f * p[IRON] * f);
    }
};
} // namespace
std::unique_ptr<Engine> fxMakeEngine() { return std::make_unique<Fat>(); }
