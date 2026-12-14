// The FM chip for the music, at its own rate (49716 Hz), averaged down to the output rate. One of:
//   OPL_CHIP_EMU8950  emu8950's YM3812 (OPL2, MIT, submodule emu8950/): 9 voices, pan per channel.
//   OPL_CHIP_YMFM_OPL2  ymfm's YM3812 (BSD-3-Clause, submodule ymfm/): 9 voices, mono.
//   (default)         ymfm's YMF262 (OPL3): 18 voices, stereo.
// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: MIT
#include "opl_chip.h"

#include <new>

#if defined(OPL_CHIP_EMU8950)
extern "C" {
#include "emu8950.h"
}
#else
#include "ymfm_opl.h"
#endif

namespace {

uint32_t native_rate = 49716;
uint32_t out_rate;
uint32_t acc;  // native samples owed to the current output frame, in units of 1/out_rate

#if defined(OPL_CHIP_EMU8950)

constexpr uint32_t OPL2_CLOCK = 3579545;
OPL*               chip;
constexpr int      VOICES = 9;

void chip_reset() {
  if (!chip) chip = OPL_new(OPL2_CLOCK, native_rate);
  OPL_setChipType(chip, 2);  // YM3812
  OPL_reset(chip);
}

void chip_write(int reg, int value) {
  if (reg >= 0x100) return;  // no second bank
  if (reg >= 0xc0 && reg <= 0xc8) {
    // The OPL3's left/right bits: pan of this channel, then the OPL2's register without them.
    int lr = (value >> 4) & 3;  // bit 0 left (A), bit 1 right (B)
    OPL_setPan(chip, reg - 0xc0, (uint8_t)(((lr & 1) << 1) | (lr >> 1)));
    value &= 0x0f;
  }
  OPL_writeReg(chip, (uint32_t)reg, (uint8_t)value);
}

inline void chip_sample(int32_t& l, int32_t& r) {
  int32_t out[2];
  OPL_calcStereo(chip, out);
  l += out[0];
  r += out[1];
}

#else

class quiet_interface : public ymfm::ymfm_interface {};
quiet_interface iface;

#if defined(OPL_CHIP_YMFM_OPL2)
using chip_t = ymfm::ym3812;
constexpr uint32_t CLOCK = 3579545;
constexpr int      VOICES = 9;
#else
using chip_t = ymfm::ymf262;
constexpr uint32_t CLOCK = 14318180;
constexpr int      VOICES = 18;
#endif

chip_t* chip;
alignas(chip_t) unsigned char chip_store[sizeof(chip_t)];

void chip_reset() {
  if (!chip) chip = new (chip_store) chip_t(iface);
  chip->reset();
  native_rate = chip->sample_rate(CLOCK);
}

void chip_write(int reg, int value) {
#if defined(OPL_CHIP_YMFM_OPL2)
  if (reg >= 0x100) return;
  if (reg >= 0xc0 && reg <= 0xc8) value &= 0x0f;
  chip->write_address((uint8_t)reg);
#else
  if (reg & 0x100)
    chip->write_address_hi((uint8_t)reg);
  else
    chip->write_address((uint8_t)reg);
#endif
  chip->write_data((uint8_t)value);
}

inline void chip_sample(int32_t& l, int32_t& r) {
  chip_t::output_data out;
  chip->generate(&out, 1);
  l += out.data[0];
  r += out.data[chip_t::OUTPUTS > 1 ? 1 : 0];
}

#endif

}  // namespace

extern "C" int opl_chip_voices(void) { return VOICES; }

extern "C" void opl_chip_init(int rate) {
  chip_reset();
  out_rate = rate > 0 ? (uint32_t)rate : 22050;
  acc = 0;
  if (VOICES == 18) {
    opl_chip_write(0x105, 0x01);  // OPL3 mode: 18 two-operator channels, stereo
    opl_chip_write(0x104, 0x00);  // no four-operator pairs
  }
  opl_chip_write(0x001, 0x20);  // waveform select on
  opl_chip_write(0x0bd, 0x00);  // melodic mode, no rhythm section
}

extern "C" void opl_chip_write(int reg, int value) {
  if (chip) chip_write(reg, value);
}

extern "C" void opl_chip_render(int32_t* stereo, int frames, int gain) {
  if (!chip) return;
  for (int f = 0; f < frames; f++) {
    // Every native sample that falls in this output frame, averaged (a box filter: cheap, and it
    // takes the edge off what the decimation would fold back).
    int32_t l = 0, r = 0, n = 0;
    acc += native_rate;
    while (acc >= out_rate) {
      acc -= out_rate;
      chip_sample(l, r);
      n++;
    }
    if (n > 1) {
      l /= n;
      r /= n;
    }
    stereo[2 * f] += (l * gain) >> 7;
    stereo[2 * f + 1] += (r * gain) >> 7;
  }
}
