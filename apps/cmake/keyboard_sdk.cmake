# Preserve the legacy SDK environment when Ninja reconfigures in a new shell.
foreach(path_setting IN ITEMS HPM_SDK_BASE GNURISCV_TOOLCHAIN_PATH)
    if(NOT DEFINED ${path_setting} AND DEFINED ENV{${path_setting}})
        set(${path_setting} "$ENV{${path_setting}}" CACHE PATH "Path used by the HPM SDK")
    endif()
    if(NOT ${path_setting})
        message(FATAL_ERROR "Set ${path_setting} in the environment or pass -D${path_setting}=<path> when configuring.")
    endif()
    set(ENV{${path_setting}} "${${path_setting}}")
endforeach()
set(HPM_SDK_TOOLCHAIN_VARIANT "$ENV{HPM_SDK_TOOLCHAIN_VARIANT}" CACHE STRING "HPM SDK toolchain variant")
set(ENV{HPM_SDK_TOOLCHAIN_VARIANT} "${HPM_SDK_TOOLCHAIN_VARIANT}")

# Pass the same Python interpreter to the legacy SDK and project generators.
if(NOT python_exec)
    find_package(Python3 3.8 REQUIRED COMPONENTS Interpreter)
    set(python_exec "${Python3_EXECUTABLE}")
endif()

get_filename_component(keyboard_board_path "${CMAKE_CURRENT_LIST_DIR}/../../boards" ABSOLUTE)
set(BOARD_SEARCH_PATH "${keyboard_board_path}"
    CACHE PATH "Directory containing HPM board definitions")
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE flash_xip)
endif()
