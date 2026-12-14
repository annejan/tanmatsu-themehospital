// The music synth's cost on the badge, with nobody at it: when /sd/th/oplbench exists, render 8 s of
// /sd/th/bench.mid on core 1 at the game's rate, log the time, and go back to the launcher.
// SPDX-License-Identifier: MIT
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "opl_chip.h"
#include "opl_midi.h"
#include "oplbench.h"
#include "thsdl_platform.h"
#include "tpk_sdlog.h"

static const char       *TAG = "oplbench";
static SemaphoreHandle_t done;

static void bench_task(void *arg) {
    (void)arg;
    FILE *f = fopen("/sd/th/bench.mid", "rb");
    if (!f) {
        ESP_LOGE(TAG, "no /sd/th/bench.mid");
        xSemaphoreGive(done);
        vTaskDelete(NULL);
    }
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *data = malloc(size);
    fread(data, 1, size, f);
    fclose(f);
    midi_file_t *mf = midi_file_open(data, size);
    const int    rate = 22050, block = 256, seconds = 8;
    static int32_t acc[2 * 256];
    opl_midi_reset(rate);
    int64_t t0 = esp_timer_get_time();
    for (int n = 0; n < rate * seconds / block; n++) midi_file_render(mf, acc, block, rate, 128);
    int64_t us = esp_timer_get_time() - t0;
    ESP_LOGI(TAG, "%d s of music in %lld ms: %.1f%% of a core, peak %d of %d voices", seconds, us / 1000,
             us / (seconds * 10000.0), opl_midi_peak_voices(), opl_chip_voices());
    midi_file_close(mf);
    free(data);
    xSemaphoreGive(done);
    vTaskDelete(NULL);
}

bool oplbench_run(const char *bank_path) {
    struct stat st;
    if (stat("/sd/th/oplbench", &st) != 0) return false;
    if (!thsdl_music_load_bank(bank_path)) ESP_LOGE(TAG, "no bank %s", bank_path);
    done = xSemaphoreCreateBinary();
    xTaskCreatePinnedToCore(bench_task, "oplbench", 8192, NULL, 10, NULL, 1);
    xSemaphoreTake(done, portMAX_DELAY);
    tpk_sdlog_flush();
    return true;
}
