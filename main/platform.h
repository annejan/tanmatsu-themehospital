// The badge side of thsdl (platform.c). SPDX-License-Identifier: MIT
#pragma once
#include <stdbool.h>
#include <stdint.h>

// Display, keyboard and sound; after bsp_device_initialize().
bool platform_init(void);
// Fn + Esc was pressed.
bool platform_quit_requested(void);
// The Lua collector's pause after the free PSRAM (main.c); from the game task, once a second.
void th_lua_gc_adapt(void);
#ifdef TH_AUTOTEST
// Set by main.c before CorsixTH runs: the autotest has a saved game to run, for this long (platform.c).
extern uint32_t platform_autotest_ms;
#endif
