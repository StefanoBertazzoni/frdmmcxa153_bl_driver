
# Copyright 2026 NXP
#
# SPDX-License-Identifier: BSD-3-Clause

cmake_minimum_required(VERSION 3.22.0)

cmake_path(APPEND conf_file_path ${CMAKE_CURRENT_LIST_DIR} ${board} prj.conf)
set(CONF_FILE ${conf_file_path} ${CONF_FILE})
include(${SdkRootDirPath}/cmake/extension/mcux.cmake)

project(frdmmcxa153_bl_driver LANGUAGES C CXX ASM PROJECT_BOARD_PORT_PATH ${board_root}/${board}/driver_examples/pwm)

include(${SdkRootDirPath}/CMakeLists.txt)


include(${board}/board_files.cmake)


mcux_add_include(
    INCLUDES pwm
)
mcux_convert_binary(BINARY ${APPLICATION_BINARY_DIR}/${MCUX_SDK_PROJECT_NAME}.bin)

mcux_add_include(INCLUDES .)

# BEGIN AUTO-ADDED BY MCUXPRESSO EXTENSION
mcux_add_source(BASE_PATH ${CMAKE_CURRENT_LIST_DIR}
	SOURCES "adc_conf.c")
# END AUTO-ADDED BY MCUXPRESSO EXTENSION

# BEGIN AUTO-ADDED BY MCUXPRESSO EXTENSION
mcux_add_source(BASE_PATH ${CMAKE_CURRENT_LIST_DIR}
	SOURCES "eqdc_conf.c")
# END AUTO-ADDED BY MCUXPRESSO EXTENSION

# BEGIN AUTO-ADDED BY MCUXPRESSO EXTENSION
mcux_add_source(BASE_PATH ${CMAKE_CURRENT_LIST_DIR}
	SOURCES "bl_driver_main.c")
# END AUTO-ADDED BY MCUXPRESSO EXTENSION

mcux_add_armgcc_configuration(
    TARGETS debug
    CC "-O2"
)

mcux_add_macro(
    CC "-DPRINTF_ADVANCED_ENABLE=1\
       -DPRINTF_FLOAT_ENABLE=1\
       -DSCANF_ADVANCED_ENABLE=1\
       -DSCANF_FLOAT_ENABLE=1"
)