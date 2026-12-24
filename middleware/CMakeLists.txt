# Copyright (c) 2022 HPMicro
# SPDX-License-Identifier: BSD-3-Clause
# Legacy SDK workspaces may already register this directory.
include_guard(GLOBAL)

add_subdirectory_ifdef(CONFIG_A_CHERRYSH cherrysh)

if(DEFINED CONFIG_A_CHERRYSH)
    if (${CONFIG_A_CHERRYSH})
        sdk_compile_definitions("-DCONFIG_A_CHERRYSH=1")
    endif()
endif()
