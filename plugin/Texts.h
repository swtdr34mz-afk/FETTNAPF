/* the tooltips and the short offline manual */
#pragma once
#include "SwtdHelp.h"
static const swtd::TipText kTips[] = {
    { "FAT", u8"The big one: tube, iron, low bump and air, all together." },
    { "INPUT", u8"How hot it goes in. The level is mostly matched, so you hear the sound and not the volume." },
    { "TUBE", u8"Warm, even harmonics that grow with the level." },
    { "IRON", u8"The transformer: thicker lows, rounder hits." },
    { "LOW BUMP", u8"A lift at 75 Hz." },
    { "AIR", u8"A soft lift at the very top." },
    { "CUT", u8"A low cut in front of everything." },
    { "OUTPUT", u8"The level at the end." },
    { "DISPLAY", u8"The tubes glow with the load. The curve is what LOW BUMP, AIR and CUT do." },
    { "PRESET", u8"Click: the list, save and folder. The arrows: the one before, the next." },
    { "PRO", u8"Every control. The same sound, only more knobs." },
};
static const swtd::ManLine kManual[] = {
    { 'P', u8"An input channel that makes everything bigger.", u8"" },
    { 'H', u8"Fat in 10 seconds", u8"" },
    { 'R', u8"STEP 1", u8"Load it first on a track (maker swtdr34mz)." },
    { 'R', u8"STEP 2", u8"Turn FAT." },
    { 'R', u8"STEP 3", u8"Turn INPUT up for more dirt, OUTPUT for the level." },
    { 'H', u8"Good to know", u8"" },
    { 'P', u8"The lowest octave never touches the tube, only the transformer: a sub stays a sub, however fat it gets.", u8"" },
    { 'H', u8"Good to know", u8"" },
    { 'P', u8"Right-click a knob for MIDI Learn. Double-click: back to the default. Cmd/Ctrl-click: type a value. Shift while turning: fine.", u8"" },
    { 0, nullptr, nullptr },
};
