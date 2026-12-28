# Copyright (c) 2021 HPMicro
# SPDX-License-Identifier: BSD-3-Clause

cmake_minimum_required(VERSION 3.13)

set(HPM_SDK_LD_NO_NANO_SPECS 1)
set(CONFIG_ECLIPSE_THREADX 1)
set(CONFIG_CHERRYUSB 1)
set(CONFIG_CHERRYRB 1)
set(CONFIG_A_CHERRYSH 1)
set(CONFIG_SHELL_INTERFACE "uart")
set(CONFIG_USB_DEVICE 1)
set(CONFIG_USB_DEVICE_HID 1)

# set(CONFIG_HPM_MATH 1)
# set(CONFIG_HPM_MATH_DSP 1)
# set(SES_TOOLCHAIN_VARIANT "Andes")
# set(RV_ARCH "rv32imafc")
# set(RV_ABI "ilp32f")
# set(HPM_MATH_DSP_SES_LIB "libdspf")

include(cmake/keyboard_sdk.cmake)
set(KEYBOARD "" CACHE STRING "Keyboard model, for example keychron/q3_he_8k_v3")
string(REPLACE "/" "_" keyboard_project "${KEYBOARD}")
string(TOUPPER "${keyboard_project}" keyboard_project)
set(rgb_config "${CMAKE_CURRENT_SOURCE_DIR}/keychron/keyboard/keymap/keychron_config.h")
set(rgb_generator "${CMAKE_CURRENT_SOURCE_DIR}/tool/generate_rgb_matrix_center.py")
execute_process(
    COMMAND "${python_exec}" "${rgb_generator}" "${rgb_config}"
            "${CMAKE_CURRENT_BINARY_DIR}/generated/rgb_matrix_center.h"
            "--app-name-file=${CMAKE_CURRENT_BINARY_DIR}/generated/app-name.txt"
            "--keyboard=${keyboard_project}"
    RESULT_VARIABLE rgb_result
    OUTPUT_VARIABLE rgb_keyboard_header
    OUTPUT_STRIP_TRAILING_WHITESPACE
)
if(NOT rgb_result STREQUAL "0")
    message(FATAL_ERROR "Keyboard configuration failed: ${rgb_result}")
endif()
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${rgb_config}" "${rgb_generator}" "${rgb_keyboard_header}")

# HPM SDK derives all four output names when the package is loaded.
file(STRINGS "${CMAKE_CURRENT_BINARY_DIR}/generated/app-name.txt" APP_NAME)
message(STATUS "Firmware image: ${APP_NAME}.bin")
find_package(hpm-sdk REQUIRED HINTS "$ENV{HPM_SDK_BASE}")
sdk_compile_definitions(-D__DISABLE_AUTO_NEGO=0)
sdk_compile_definitions(-D__threadx_irq_stack_top=_stack)
sdk_compile_definitions(-DCONFIG_THREADX=1)
sdk_compile_definitions(-DCONFIG_LOG_LEVEL=-5)
sdk_compile_definitions(-DTHREAD_REPL_PRIORITY=8)
sdk_compile_definitions(-DTHREAD_EXEC_PRIORITY=9)

# set keyconfig
sdk_compile_definitions(-DKEYCONFIG_USE_BOARDV2)

sdk_compile_options("-O3")

project(keychron_mkf)

add_subdirectory(../middleware "${CMAKE_CURRENT_BINARY_DIR}/app_middleware")

if(NOT keyboard_project STREQUAL "")
    sdk_compile_definitions(KEYCHRON_CONFIG_FROM_BUILD "${keyboard_project}")
endif()
get_filename_component(keyboard_header_name "${rgb_keyboard_header}" NAME)
message(STATUS "Keyboard configuration: ${keyboard_header_name}")

set(ANALOG_TRAVEL_VARIANT "auto" CACHE STRING "Analog travel curve profile or auto")
if(ANALOG_TRAVEL_VARIANT STREQUAL "auto")
    # Keep the existing profile selection for 3.4 V models.
    set(hall_3p4v_keyboards
        keychron_q1_he_8k_v2.h
        keychron_q2_he_8k_v2.h
        keychron_q3_he_8k_v3.h
        keychron_q5_he_8k_v3.h
        keychron_q6_he_8k_v3.h
        keychron_q18_he_8k.h
    )
    set(hall_3p4v_35sw_keyboards
        keychron_carbon_75_he_8k.h
        keychron_Z2-60_he_8k.h
    )
    if(keyboard_header_name IN_LIST hall_3p4v_keyboards)
        set(ANALOG_TRAVEL_VARIANT "6sw_hall3p4v")
    elseif(keyboard_header_name IN_LIST hall_3p4v_35sw_keyboards)
        set(ANALOG_TRAVEL_VARIANT "35sw")
    else()
        set(ANALOG_TRAVEL_VARIANT "32sw")
    endif()
endif()
set(analog_travel_profiles
    005RT_10sw 15sw 19sw 24sw 25sw 26sw 27sw 28sw 29sw 31sw 32sw 35sw 6sw_hall3p4v
)
if(NOT ANALOG_TRAVEL_VARIANT IN_LIST analog_travel_profiles)
    message(FATAL_ERROR "Unknown analog travel profile '${ANALOG_TRAVEL_VARIANT}'. Use auto or one of: ${analog_travel_profiles}")
endif()

if(ANALOG_TRAVEL_VARIANT STREQUAL "35sw")
    sdk_compile_definitions(ANALOG_TRAVEL_LEGACY_35SW=1)
elseif(ANALOG_TRAVEL_VARIANT STREQUAL "26sw" OR ANALOG_TRAVEL_VARIANT STREQUAL "27sw")
    sdk_compile_definitions(ANALOG_TRAVEL_LEGACY_IHSW=1)
endif()
message(STATUS "Analog travel curve source profile: ${ANALOG_TRAVEL_VARIANT}")

#add_subdirectory(keychron)
#keychron
sdk_inc(keychron/keyboard)
sdk_app_src(keychron/keyboard/profiles.c)
sdk_app_src(keychron/keyboard/keyboard_common.c)

sdk_inc(keychron/keyboard/keymap)
sdk_app_src(keychron/keyboard/keymap/led_map.c)

sdk_inc(keychron/common)
sdk_app_src(keychron/common/factory_test.c)
sdk_app_src(keychron/common/hardware_id.c)
sdk_app_src(keychron/common/keychron_common.c)
sdk_app_src(keychron/common/keychron_raw_hid.c)
sdk_app_src(keychron/common/keychron_task.c)
sdk_app_src(keychron/common/repeat_lock.c)
#sdk_app_src(keychron/common/matrix.c)
sdk_app_src(keychron/common/led.c)
sdk_app_src(keychron/common/SideLed_common.c)
sdk_app_src(keychron/common/usb_8k_report_rate.c)
sdk_app_src(keychron/common/bootloader_confirm.c)
sdk_app_src(keychron/common/dfu_info.c)

sdk_inc(keychron/latching_key)
sdk_app_src(keychron/latching_key/latching_key.c)
sdk_app_src(keychron/latching_key/latching_turbo.c)

sdk_inc(keychron/tap_dance)
sdk_app_src(keychron/tap_dance/keychron_tap_dance.c)

sdk_inc(keychron/macro_repeat)
sdk_app_src(keychron/macro_repeat/macro_repeat.c)

sdk_inc(keychron/analog_matrix)
sdk_inc(keychron/rgb_perkey_mix)
sdk_app_src(keychron/rgb_perkey_mix/retail_demo.c)
sdk_app_src(keychron/rgb_perkey_mix/keychron_rgb.c)
sdk_app_src(keychron/rgb_perkey_mix/mixed_rgb.c)
sdk_app_src(keychron/rgb_perkey_mix/per_key_rgb.c)
sdk_app_src(keychron/analog_matrix/action_joystick.c)
sdk_app_src(keychron/analog_matrix/action_okmc.c)
sdk_app_src(keychron/analog_matrix/action_rapid_trigger.c)
sdk_app_src(keychron/analog_matrix/action_regular_trigger.c)
sdk_app_src(keychron/analog_matrix/action_toggle.c)
sdk_app_src(keychron/analog_matrix/action_xinput.c)
sdk_app_src(keychron/analog_matrix/action_dkr.c)
sdk_app_src(keychron/analog_matrix/analog_matrix.c)
sdk_app_src(keychron/analog_matrix/analog_travel.c)
sdk_app_src(keychron/analog_matrix/analog_matrix_drift_calibration.c)
sdk_app_src(keychron/analog_matrix/analog_matrix_scan.c)
sdk_app_src(keychron/analog_matrix/eeprom_he.c)
sdk_app_src(keychron/analog_matrix/game_controller_common.c)
sdk_app_src(keychron/analog_matrix/profile.c)
sdk_app_src(keychron/analog_matrix/sqrt.c)
#sdk_app_src(keychron/analog_matrix/usb_descriptor_override.c) # QMK/LUFA specific, not compatible with CherryUSB
sdk_app_src(keychron/analog_matrix/action_socd.c)

# configs
sdk_inc(configs)

# common
sdk_inc(common)
sdk_app_src(common/boot_flag.c)
sdk_app_src(common/exception.c)

# drivers
sdk_inc(drivers/eeprom)
sdk_app_src(drivers/eeprom/eeprom_driver.c)
sdk_app_src(drivers/eeprom/eeprom_wear_leveling.c)

sdk_inc(drivers/encoder)
sdk_app_src(drivers/encoder/encoder_driver.c)

sdk_inc(drivers/wdg)
sdk_app_src(drivers/wdg/wdg_driver.c)

# USB logging headers used by the Hall driver.
sdk_inc(services/usb_log)
sdk_app_src(services/usb_log/usb_log.c)

sdk_inc(drivers/hall)
sdk_app_src(drivers/hall/hall_driver.c)

# sdk_inc(drivers/haptic)

sdk_inc(drivers/wear_leveling)
sdk_app_src(drivers/wear_leveling/hpm_nor_flash.c)
sdk_app_src(drivers/wear_leveling/wear_leveling_driver.c)

#sdk_inc(drivers/ws2812)
#sdk_app_src(drivers/ws2812/ws2812_driver.c)

sdk_inc(drivers/sn3734)
sdk_app_src(drivers/sn3734/sn3734-spi.c)

sdk_inc(drivers/sn27351)
sdk_app_src(drivers/sn27351/snled27351-spi.c)
sdk_app_src(drivers/sn27351/spi_master.c)

sdk_inc(drivers/wb20144p_v0.3)
sdk_app_src(drivers/wb20144p_v0.3/wb20144p.c)

sdk_inc(drivers/chyt3810)
sdk_app_src(drivers/chyt3810/chyt_3810_spi.c)
#sdk_app_src(drivers/chyt3810/spi_master.c)

sdk_inc(drivers/chyt6028)
sdk_app_src(drivers/chyt6028/chyt6028_spi.c)

sdk_inc(drivers/valve)
sdk_app_src(drivers/valve/valve_driver.c)

sdk_inc(drivers/usr_gpio)
sdk_app_src(drivers/usr_gpio/usr_gpio.c)

# libs
sdk_inc(libs/bitwise)
sdk_app_src(libs/bitwise/bitwise.c)

sdk_inc(libs/color)
sdk_app_src(libs/color/color.c)

sdk_inc(libs/fnv)
sdk_app_src(libs/fnv/hash_64a.c)

sdk_inc(libs/lib8tion)
sdk_app_src(libs/lib8tion/lib8tion.c)

sdk_inc(libs/wear_leveling)
sdk_app_src(libs/wear_leveling/wear_leveling.c)

# services
sdk_inc(services)

sdk_inc(services/action)
sdk_app_src(services/action/action.c)
sdk_app_src(services/action/action_layer.c)
sdk_app_src(services/action/tri_layer.c)

sdk_inc(services/debounce)
sdk_app_src(services/debounce/keychron_debounce.c)
sdk_app_src(services/debounce/asym_eager_defer_pk.c)
sdk_app_src(services/debounce/none.c)
sdk_app_src(services/debounce/sym_defer_g.c)
sdk_app_src(services/debounce/sym_defer_pk.c)
sdk_app_src(services/debounce/sym_defer_pr.c)
sdk_app_src(services/debounce/sym_eager_pk.c)
sdk_app_src(services/debounce/sym_eager_pr.c)

sdk_inc(services/dynamic_keyconfig)
#sdk_app_src(services/dynamic_keyconfig/dynamic_keyconfig.c)

sdk_inc(services/dynamic_keymap)
sdk_app_src(services/dynamic_keymap/dynamic_keymap.c)

sdk_inc(services/eeconfig)
sdk_app_src(services/eeconfig/eeconfig.c)

sdk_inc(services/encoder)
sdk_app_src(services/encoder/encoder.c)

# sdk_inc(services/haptic)

sdk_inc(services/indicators_effect)
sdk_app_src(services/indicators_effect/indicators_effect.c)

sdk_inc(services/interface)
sdk_inc(services/joystick)
sdk_app_src(services/joystick/joystick.c)
sdk_app_src(services/interface/interface_usb.c)
sdk_app_src(services/interface/acto_interface.c)
#sdk_app_src(services/interface/interface.c) # replaced by acto_interface.c when APDAPTIVE_NKRO_ENABLE

sdk_inc(services/keyboard)
sdk_app_src(services/keyboard/keyboard.c)

sdk_inc(services/linear)

sdk_inc(services/matrix)
sdk_app_src(services/matrix/matrix.c)

sdk_inc(services/process)
sdk_app_src(services/process/process_rgb.c)
sdk_app_src(services/process/process_space_cadet.c)
sdk_app_src(services/process/process_tri_layer.c)
sdk_app_src(services/process/process_grave_esc.c)

sdk_inc(services/protocol)
sdk_app_src(services/protocol/protocol.c)
sdk_app_src(services/protocol/thread_hid_kbd.c)
sdk_app_src(services/protocol/thread_hid_raw.c)
sdk_app_src(services/protocol/thread_main.c)
sdk_app_src(services/protocol/thread_usb_evt.c)
sdk_app_src(services/protocol/thread_rgb_matrix.c)

sdk_inc(services/rgb_matrix)
sdk_inc(services/rgb_matrix/animations)
sdk_inc(services/rgb_matrix/animations/runners)
sdk_inc(${CMAKE_CURRENT_BINARY_DIR}/generated)
sdk_app_src(services/rgb_matrix/rgb_matrix_drivers.c)
sdk_app_src(services/rgb_matrix/rgb_matrix.c)
sdk_app_src(services/rgb_matrix/openrgb.c)

sdk_inc(services/send_string)
sdk_app_src(services/send_string/send_string.c)

sdk_inc(services/timer)
sdk_app_src(services/timer/timer.c)

sdk_inc(services/keycode_cfg)
sdk_app_src(services/keycode_cfg/keycode_config.c)

sdk_inc(services/via)
sdk_app_src(services/via/via.c)
sdk_inc(services/via_extensions)
sdk_app_src(services/via_extensions/via_extensions.c)

# temp
sdk_inc(temp/inc)
sdk_app_src(temp/src/main.c)

execute_process(
    COMMAND "${PYTHON_EXECUTABLE}" -c "import jinja2"
    RESULT_VARIABLE SES_JINJA2_RESULT
    OUTPUT_QUIET
    ERROR_QUIET
)
if(SES_JINJA2_RESULT EQUAL 0)
    generate_ses_project()
else()
    message(STATUS "Segger project generation skipped: Python module jinja2 is not installed")
endif()
