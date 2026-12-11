
# Copyright 2026 NXP
#
# SPDX-License-Identifier: BSD-3-Clause

mcux_add_configuration(
    CC "-DSDK_DEBUGCONSOLE=1"
    CX "-DSDK_DEBUGCONSOLE=1"
)


mcux_add_source(
    SOURCES frdmmcxa153/board.c
            frdmmcxa153/board.h
)

mcux_add_include(
    INCLUDES frdmmcxa153
)

mcux_add_source(
    SOURCES frdmmcxa153/clock_config.c
            frdmmcxa153/clock_config.h
)

mcux_add_include(
    INCLUDES frdmmcxa153
)

mcux_add_source(
    SOURCES bl_driver/pin_mux.c
            bl_driver/pin_mux.h
)

mcux_add_include(
    INCLUDES bl_driver
)

mcux_add_source(
    SOURCES bl_driver/app.h
            bl_driver/hardware_init.c
)

mcux_add_include(
    INCLUDES bl_driver
)
