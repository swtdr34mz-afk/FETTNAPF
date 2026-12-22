#include "fxtest.h"
enum { FAT, INPUT, TUBE, IRON, BUMP, AIR, CUT, OUTPUT };
void pluginTests()
{
    auto v = values(); double last = -200;
    for (float f : {0.0f, 0.5f, 1.0f}) { v[FAT] = f; v[TUBE] = 1; auto o = run(v, sine(48000, 2, 400, -12), 48000); const double b = toneDb(o.L, 400, 48000, 48000), h = toneDb(o.L, 800, 48000, 48000) - b; std::printf("  FAT %.0f %%: second harmonic %.0f dB, level %+.1f dB\n", (double)f * 100, h, b + 12); CHECK(h > last, "FAT does not get fatter"); last = h; }
    CHECK(last > -30, "too clean");
    v = values(); v[FAT] = 1; v[TUBE] = v[IRON] = 1; auto o = run(v, sine(48000, 2, 40, -12), 48000); const double h = toneDb(o.L, 80, 48000, 48000) - toneDb(o.L, 40, 48000, 48000); std::printf("  a 40 Hz sub: second harmonic %.0f dB\n", h); CHECK(h < -28, "the tube gets at the sub");
    o = run(v, sine(48000, 2, 9000, -6), 48000); CHECK(toneDb(o.L, 3000, 48000, 48000) - toneDb(o.L, 9000, 48000, 48000) < -50, "aliasing");
    v = values(); v[FAT] = 0; v[TUBE] = v[IRON] = 0; auto in = sine(48000, 1, 1000, -30); CHECK(std::fabs(rms(run(v, in, 48000).L, 24000) - rms(in.L, 24000)) < 0.3, "not neutral at zero");
}
