# SPDX-FileCopyrightText: 2024 Nicolai Electronics
# SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
# SPDX-License-Identifier: CC0-1.0
cmake_minimum_required(VERSION 3.16)
# The port kit's components (submodule port-kit/), one by one: the app stays
# MIT, so the GPL ones (tpk_crashlog, tpk_audio_ring, tpk_profiler) are left
# out. TH_PROFILE=1 adds the profiler for local builds only, never published.
set(EXTRA_COMPONENT_DIRS
    ${CMAKE_CURRENT_LIST_DIR}/port-kit/components/tpk_badge_hid
    ${CMAKE_CURRENT_LIST_DIR}/port-kit/components/tpk_sdlog)
if(DEFINED ENV{TH_PROFILE})
    list(APPEND EXTRA_COMPONENT_DIRS ${CMAKE_CURRENT_LIST_DIR}/port-kit/components/tpk_profiler)
endif()
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(application)
