# Copyright (c) 2024 Nordic Semiconductor ASA
# Copyright (c) 2026 AutoCard
# SPDX-License-Identifier: Apache-2.0

if(CONFIG_BOARD_NRF54LXX_NRF54L15_CPUAPP_NS)
	set(TFM_PUBLIC_KEY_FORMAT "full")
endif()

if(CONFIG_TFM_FLASH_MERGED_BINARY)
	set_property(TARGET runners_yaml_props_target PROPERTY hex_file tfm_merged.hex)
endif()

board_runner_args(pyocd "--target=nrf54l" "--frequency=2000000")
include(${ZEPHYR_BASE}/boards/common/pyocd.board.cmake)
