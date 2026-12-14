idf_component_register(
    SRCS main.c platform.c luaprof.c crash.c oplbench.c
    PRIV_REQUIRES badge-bsp pax-gfx tpk_badge_hid tpk_sdlog esp_system esp_app_format bootloader_support usb corsixth thsdl opl lua fatfs nvs_flash esp_timer esp_pm esp_driver_ppa esp_driver_dma esp_driver_i2s
                  esp_lcd esp_mm
    INCLUDE_DIRS ".")
# The game's Lua state gets an allocator in PSRAM (main.c).
target_link_libraries(${COMPONENT_LIB} INTERFACE "-Wl,--wrap=luaL_newstate")
# A crash goes back to the launcher, and the next start logs it (crash.c, from tanmatsu-lara)
target_link_libraries(${COMPONENT_LIB} INTERFACE "-Wl,--wrap=esp_panic_handler")
# TH_AUTOTEST=1 ./build.sh: clicks into the first level by itself (for testing).
if(DEFINED ENV{TH_AUTOTEST})
    target_compile_definitions(${COMPONENT_LIB} PRIVATE TH_AUTOTEST)
endif()
if(DEFINED ENV{TH_PROFILE})
    target_compile_definitions(${COMPONENT_LIB} PRIVATE TH_PROFILE)
    idf_component_get_property(prof tpk_profiler COMPONENT_LIB)
    target_link_libraries(${COMPONENT_LIB} PRIVATE ${prof})
endif()
