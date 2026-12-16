// Theme Hospital on the Tanmatsu: CorsixTH (the fork in components/corsixth/CorsixTH) with a software
// renderer. From why-th (sebastius/why2025-tanmatsu apps/why-th/main/main.c, be56e31), with the SD log
// and the crash record of the other Tanmatsu ports.
// The game's files go in /sd/th: CorsixTH/ (CorsixTH's Lua scripts and graphics) and hospital/ (the
// original game's files). An install from the app repository brings CorsixTH/ along in the app's folder
// (tools/bundle.py); that copy comes first, because it matches the binary. SPDX-License-Identifier: MIT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "bsp/device.h"
#include "bsp/display.h"
#include "bsp/storage.h"
#include "crash.h"
#include "esp_app_desc.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_pm.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lauxlib.h"
#include "lua.h"
#include "nvs_flash.h"
#include "oplbench.h"
#include "pax_fonts.h"
#include "pax_gfx.h"
#include "platform.h"
#include "SDL.h"
#include "thsdl_platform.h"
#include "tpk_sdlog.h"
#ifdef TH_PROFILE
#include "luaprof.h"
#endif

static const char *TAG = "th";

#define ROOT    "/sd/th"
#define SCRIPTS_APP "/sd/apps/com.annejan.themehospital/CorsixTH/CorsixTH.lua"  // from the app repository
#define SCRIPTS     ROOT "/CorsixTH/CorsixTH.lua"                                // copied by hand
#define GAME    ROOT "/hospital"
#ifdef TH_AUTOTEST
#define CONFIG  ROOT "/autotest"  // settings and saves of its own: a test run never writes over the player's
#define AUTOTEST_SAVE      CONFIG "/CorsixTH/Saves/test.sav"   // put there by hand: runs 6 minutes
#define AUTOTEST_AUTOSAVES CONFIG "/CorsixTH/Saves/Autosaves"  // from the run before: loads the newest
#else
#define CONFIG  ROOT "/config"
#endif

int       corsixth_run(int argc, char **argv);
uint16_t *th_soft_frame_begin(int width, int height, int *stride);
void      th_soft_frame_end(void);

// ---- Lua in PSRAM, with a garbage collector that keeps the heap close to what is in use (the default
// lets it grow to twice that).
static void *lua_alloc(void *ud, void *ptr, size_t osize, size_t nsize) {
    (void)ud;
    (void)osize;
    if (nsize == 0) {
        heap_caps_free(ptr);
        return NULL;
    }
    return heap_caps_realloc(ptr, nsize, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
}

// The pause of the collector: a new cycle starts when the heap has grown to pause% of what was in use after
// the last one. 125 is faster; with little PSRAM left the heap may not grow as far.
#define GC_PAUSE     125
#define GC_PAUSE_LOW 110
static lua_State *game_lua;
static int        gc_pause = GC_PAUSE;

void th_lua_gc_adapt(void) {
    if (!game_lua) return;
    size_t free_kb = heap_caps_get_free_size(MALLOC_CAP_SPIRAM) / 1024;
    int    pause   = free_kb < 4096 ? GC_PAUSE_LOW : free_kb > 6144 ? GC_PAUSE : gc_pause;
    if (pause == gc_pause) return;
    gc_pause = pause;
    lua_gc(game_lua, LUA_GCINC, pause, 400, 0);
    ESP_LOGI(TAG, "%u KB of PSRAM free: Lua collector pause %d%%", (unsigned)free_kb, pause);
}

lua_State *__wrap_luaL_newstate(void) {
    lua_State *L = lua_newstate(lua_alloc, NULL);
    if (L) lua_gc(L, LUA_GCINC, GC_PAUSE, 400, 0);
    if (!game_lua) game_lua = L;
#ifdef TH_PROFILE
    if (L) luaprof_attach(L);
#endif
    return L;
}

// ---- the first start: CorsixTH's settings for the badge
static void make_config(void) {
    mkdir(CONFIG, 0777);
    mkdir(CONFIG "/CorsixTH", 0777);
#ifndef TH_AUTOTEST  // the autotest starts from the same settings each time
    struct stat st;
    if (stat(CONFIG "/CorsixTH/config.txt", &st) == 0) return;
#endif
    FILE *f = fopen(CONFIG "/CorsixTH/config.txt", "w");
    if (!f) return;
    fputs("-- Settings for the Tanmatsu; CorsixTH adds the rest.\n"
          "theme_hospital_install = [[" GAME "]]\n"
          "width = 640\n"
          "height = 480\n"
          "fullscreen = false\n"
          "play_intro = false\n"
          "movies = false\n"
          "check_for_updates = false\n"
          "audio_frequency = 22050\n"
#ifdef TH_AUTOTEST
          "autosave_frequency = 3\n"  // each game day
#endif
          ,
          f);
    fclose(f);
}

// A message on the panel until a key, a click or Fn + Esc, then back to the launcher. Only before the game runs.
static void fail(const char *why) {
    ESP_LOGE(TAG, "%s", why);
    tpk_sdlog_flush();
    int       stride;
    uint16_t *px = th_soft_frame_begin(640, 480, &stride);
    if (px) {
        pax_buf_t fb;
        pax_buf_init(&fb, px, stride, 480, PAX_BUF_16_565RGB);
        pax_background(&fb, 0xFF000000);
        pax_draw_text(&fb, 0xFFE03020, pax_font_sky_mono, 24, 40, 40, "Theme Hospital (CorsixTH)");
        pax_draw_text(&fb, 0xFFFFFFFF, pax_font_sky_mono, 16, 40, 100, why);
        pax_draw_text(&fb, 0xFFA0A0A0, pax_font_sky_mono, 16, 40, 420, "Press any key to return to the launcher");
        pax_buf_destroy(&fb);
        th_soft_frame_end();
    }
    // A key that was down at the start is released about now: that is not an answer.
    vTaskDelay(pdMS_TO_TICKS(500));
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
    }
    for (;;) {
        if (SDL_PollEvent(&e) &&
            (e.type == SDL_KEYDOWN || e.type == SDL_MOUSEBUTTONDOWN || e.type == SDL_QUIT)) {
            break;
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }
    tpk_sdlog_stop();
    bsp_device_restart_to_launcher();
}

static char interpreter[96];  // "--interpreter=" and the CorsixTH.lua that main_task found

static void game_task(void *arg) {
    (void)arg;
    char *argv[] = {"corsix-th", interpreter, NULL, NULL};
    int   argc   = 2;
#ifdef TH_AUTOTEST
    struct stat st;
    if (stat(AUTOTEST_SAVE, &st) == 0) {
        argv[argc++]         = "--load=test.sav";
        platform_autotest_ms = 360000;
    } else if (stat(AUTOTEST_AUTOSAVES, &st) == 0) {
        argv[argc++]         = "--continue=newest";
        platform_autotest_ms = 90000;
    }
    ESP_LOGI(TAG, "autotest: %s", argc > 2 ? argv[2] : "level 1");
#endif
    int code = corsixth_run(argc, argv);
    ESP_LOGI(TAG, "CorsixTH exits (%d): back to the launcher", code);
    tpk_sdlog_stop();
    bsp_device_restart_to_launcher();
}

// Mounts the card: the BSP's mount can fail while the card wakes up (tanmatsu-lara, mount_sd_card()).
static bool mount_sd(void) {
    for (int i = 0; i < 3; i++) {
        if (bsp_storage_mount(BSP_STORAGE_TYPE_SDCARD, "/sd") == ESP_OK) return true;
        vTaskDelay(pdMS_TO_TICKS(300));
    }
    return false;
}

void app_main(void) {
    bool crashed = crash_pending();
    // Never erase here: the launcher's settings (WiFi) live in NVS.
    nvs_flash_init();
    bsp_configuration_t cfg = {.display = {.requested_color_format = BSP_DISPLAY_COLOR_FORMAT_16_565RGB, .num_fbs = 2}};
    if (bsp_device_initialize(&cfg) != ESP_OK || !platform_init()) {
        ESP_LOGE(TAG, "badge init failed");
        bsp_device_restart_to_launcher();
    }
    static esp_pm_lock_handle_t pm;
    if (esp_pm_lock_create(ESP_PM_CPU_FREQ_MAX, 0, "th", &pm) == ESP_OK) esp_pm_lock_acquire(pm);

    struct stat st;
    if (!mount_sd() || stat("/sd", &st) != 0) fail("No SD card found.\n\nPut in the card with the game data.");
    mkdir(ROOT, 0777);
    tpk_sdlog_start(ROOT "/log.txt", ROOT "/log.old.txt");
    {
        const uint8_t *sha = esp_app_get_description()->app_elf_sha256;
        ESP_LOGI(TAG, "Theme Hospital (CorsixTH) for Tanmatsu, build %02x%02x%02x%02x, " __DATE__ " " __TIME__, sha[0],
                 sha[1], sha[2], sha[3]);
    }
    if (crashed) {  // this run only reports the crash of the previous one (crash.c)
        crash_report();
        tpk_sdlog_stop();
        bsp_device_restart_to_launcher();
    }
    tpk_sdlog_flush();
    const char *scripts = stat(SCRIPTS_APP, &st) == 0 ? SCRIPTS_APP : SCRIPTS;
    if (stat(scripts, &st) != 0) {
        fail("CorsixTH's files not found.\n\n"
             "Install Theme Hospital from the app repository\n"
             "to the SD card. Or copy the CorsixTH folder of\n"
             "CorsixTH (with CorsixTH.lua, Lua, Bitmap,\n"
             "Campaigns and Levels) to the folder th on the\n"
             "SD card: " ROOT "/CorsixTH/CorsixTH.lua must exist.");
    }
    if (stat(GAME "/DATA", &st) != 0) {
        fail("Game data not found.\n\n"
             "Copy the folders DATA, DATAM, LEVELS, QDATA,\n"
             "QDATAM and SOUND of Theme Hospital (GOG or the\n"
             "original CD) to the folder th/hospital on the\n"
             "SD card: " GAME "/DATA must exist.");
    }
    snprintf(interpreter, sizeof(interpreter), "--interpreter=%s", scripts);
    ESP_LOGI(TAG, "CorsixTH's files: %s", scripts);
    make_config();
    if (oplbench_run(GAME "/SOUND/SAMPLE.AD")) {
        tpk_sdlog_stop();
        bsp_device_restart_to_launcher();
    }
    if (!thsdl_music_load_bank(GAME "/SOUND/SAMPLE.AD")) ESP_LOGW(TAG, "no " GAME "/SOUND/SAMPLE.AD: no music");
    setenv("HOME", ROOT, 1);
    setenv("XDG_CONFIG_HOME", CONFIG, 1);
    setenv("USER", "PLAYER", 1);  // CorsixTH names the player after the user

    TaskHandle_t t;
    if (xTaskCreatePinnedToCoreWithCaps(game_task, "th", 64 * 1024, NULL, 4, &t, 0,
                                        MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT) != pdPASS &&
        xTaskCreatePinnedToCoreWithCaps(game_task, "th", 128 * 1024, NULL, 4, &t, 0, MALLOC_CAP_SPIRAM) !=
            pdPASS) {
        fail("no memory for the game's stack");
    }
}
