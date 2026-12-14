// An OPL3 (YMF262) for the music: ymfm's emulation (BSD-3-Clause, submodule ymfm/) at the chip's own
// rate (14.318 MHz / 288 = 49716 Hz), averaged down to the output rate.
// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: MIT
#include "opl_chip.h"

#include <new>

#include "ymfm_opl.h"

namespace {

class quiet_interface : public ymfm::ymfm_interface {};

constexpr uint32_t OPL3_CLOCK = 14318180;

quiet_interface  iface;
ymfm::ymf262    *chip;
alignas(ymfm::ymf262) unsigned char chip_store[sizeof(ymfm::ymf262)];
uint32_t         native_rate;
uint32_t         out_rate;
uint32_t         acc;  // native samples owed to the current output frame, in units of 1/out_rate

}  // namespace

extern "C" void opl_chip_init(int rate) {
    if (!chip) chip = new (chip_store) ymfm::ymf262(iface);
    chip->reset();
    native_rate = chip->sample_rate(OPL3_CLOCK);
    out_rate    = rate > 0 ? (uint32_t)rate : 22050;
    acc         = 0;
    opl_chip_write(0x105, 0x01);  // OPL3 mode: 18 two-operator channels, stereo
    opl_chip_write(0x104, 0x00);  // no four-operator pairs
    opl_chip_write(0x001, 0x20);  // waveform select on (OPL2 compatibility bit)
    opl_chip_write(0x0bd, 0x00);  // melodic mode, no rhythm section
}

extern "C" void opl_chip_write(int reg, int value) {
    if (!chip) return;
    if (reg & 0x100)
        chip->write_address_hi((uint8_t)reg);
    else
        chip->write_address((uint8_t)reg);
    chip->write_data((uint8_t)value);
}

extern "C" void opl_chip_render(int32_t *stereo, int frames, int gain) {
    if (!chip) return;
    ymfm::ymf262::output_data out;
    for (int f = 0; f < frames; f++) {
        // Every native sample that falls in this output frame, averaged (a box filter: cheap, and it
        // takes the edge off what the decimation would fold back).
        int32_t l = 0, r = 0, n = 0;
        acc += native_rate;
        while (acc >= out_rate) {
            acc -= out_rate;
            chip->generate(&out, 1);
            l += out.data[0];
            r += out.data[1];
            n++;
        }
        if (n) {
            l /= n;
            r /= n;
        }
        stereo[2 * f] += (l * gain) >> 7;
        stereo[2 * f + 1] += (r * gain) >> 7;
    }
}
