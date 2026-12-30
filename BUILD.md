# Build and flash Keychron MKF

Start with sections 1 and 2, then follow the steps for your platform in section 3 or 4. Both scripts run CMake for you. After a successful build, skip to [verification](#6-verify-the-build).

Already have a `.bin`? [Check the PID and flash the firmware](#7-flash-the-firmware). If a new keymap seems unchanged, see [testing changes to `keymap.c`](#testing-changes-to-keymapc).

1. [Get the source](#1-get-the-source)
2. [Choose a toolchain](#2-choose-a-toolchain)
3. [Linux, WSL and macOS](#3-linux-wsl-and-macos)
4. [Native Windows PowerShell](#4-native-windows-powershell)
5. [Build with CMake](#5-build-with-cmake) (optional)
6. [Verify the build](#6-verify-the-build)
7. [Flash the firmware](#7-flash-the-firmware)
8. [Saved settings and recovery](#8-saved-settings-and-recovery)
9. [Troubleshooting](#9-troubleshooting)

## 1. Get the source

Follow the [clone instructions](README.md#get-the-source). Run all commands from the repository root, alongside `apps/` and `hpm_sdk/`. On WSL, keep the checkout in the Linux file system and use a Linux toolchain.

```sh
git submodule status
git ls-tree HEAD hpm_sdk
git -C hpm_sdk rev-parse HEAD
```

The last two commands should show the same SDK commit. In the submodule status, a leading space indicates a match, `-` means the SDK is missing and `+` indicates a different revision. Save any local SDK changes before running `git submodule update --init --recursive` to restore the pinned version. The stock HPM SDK v1.5.0 lacks required CherryUSB interfaces.

### Find your build ID

Find your model in the [keyboard directory](apps/keychron/keyboard/keymap/). Each model's README lists the build ID and USB PID for each variant. The examples use the [Q6 HE 8K](apps/keychron/keyboard/keymap/q6_he_8k/readme.md) with US ANSI layout. Replace `keychron/q6_he_8k/ansi` with your ID throughout. For UK ISO on the same model, use `keychron/q6_he_8k/iso`.

## 2. Choose a toolchain

You need Git, CMake 3.24 or later, Python 3.8 or later and Ninja. The Windows script installs Ninja in the project virtual environment. Download and extract one of the toolchains below. Set `GNURISCV_TOOLCHAIN_PATH` to **the directory that contains `bin`**.

| Toolchain | Download and host platform | Compiler |
| --- | --- | --- |
| HPMicro GNU GCC | Download `rv32imac_zicsr_zifencei_multilib_b_ext-linux.tar.gz` from the [2023.10.18 release](https://github.com/hpmicro/riscv-gnu-toolchain/releases/tag/2023.10.18) for x86_64 Linux or WSL. | `bin/riscv32-unknown-elf-gcc` |
| xPack GNU RISC-V Embedded GCC | Choose `linux-x64`, `linux-arm64`, `darwin-arm64`, `darwin-x64` or `win32-x64` from the [15.2.0-1 packages and SHA-256 checksums](https://xpack-dev-tools.github.io/riscv-none-elf-gcc-xpack/blog/2025/10/23/riscv-none-elf-gcc-v15-2-0-1-released/). | `bin/riscv-none-elf-gcc` with an `.exe` extension on Windows |

## 3. Linux, WSL and macOS

### Install host tools

On Ubuntu 24.04, including Ubuntu 24.04 on WSL, run the following commands.

```sh
sudo apt update
sudo apt install git cmake ninja-build python3 python3-venv
```

On macOS, use Homebrew.

```sh
brew install cmake ninja python
```

### Configure your shell

Set the path to your extracted toolchain. Use only one of the following commands.

**HPMicro GCC on x86_64 Linux or WSL**

```sh
export GNURISCV_TOOLCHAIN_PATH="$HOME/tools/rv32imac_zicsr_zifencei_multilib_b_ext-linux"
```

**xPack on macOS, Linux or WSL**

```sh
export GNURISCV_TOOLCHAIN_PATH="$HOME/tools/xpack-riscv-none-elf-gcc-15.2.0-1"
```

For either toolchain, prepare the SDK and Python environment from the repository root.

```sh
export HPM_SDK_BASE="$(cd ./hpm_sdk && pwd -P)"
unset HPM_SDK_TOOLCHAIN_VARIANT
export CMAKE_POLICY_VERSION_MINIMUM=3.5

python3 -m venv .venv
. .venv/bin/activate
python -m pip install -r "$HPM_SDK_BASE/scripts/requirements.txt"
cmake --version
ninja --version
```

In each new shell, run `. .venv/bin/activate`. The script uses the local SDK by default. If you point `HPM_SDK_BASE` to an external SDK, the script skips the pinned revision check. Check compatibility yourself before building.

### Build the application

```sh
./mkf list-keyboards
./mkf compile -kb keychron/q6_he_8k/ansi
```

Listing keyboard IDs requires only Python 3. If the script lacks execute permission, invoke it with `sh ./mkf`.

- To switch keyboards, pass any ID from the list to `-kb`, for example `keychron/q3_he_8k/ansi_v3`. The build selects the key travel curve for that model.
- For a clean build, run `./mkf compile -c -kb keychron/q6_he_8k/ansi`. The `-c` option removes build outputs and keeps a valid configuration.
- To switch toolchains, update `GNURISCV_TOOLCHAIN_PATH` and repeat the build command. The script checks this variable, then the build cache, then `PATH`. It refreshes the CMake cache when the project, build directory, SDK path or toolchain changes.

[Verify the build](#6-verify-the-build) before flashing. Maintainers can also run [Check Linux and macOS builds](.github/workflows/check-unix-builds.yml) manually in GitHub Actions to test a clean EX99 build and an incremental rebuild on both platforms.

## 4. Native Windows PowerShell

Use Windows PowerShell 5.1 or PowerShell 7. PowerShell resolves `.\mkf` to `.\mkf.ps1`. For WSL, follow [section 3](#3-linux-wsl-and-macos). Install Git for Windows, CMake and Python with the `py` launcher or a working `python.exe` on PATH. Extract the Windows xPack toolchain from [section 2](#2-choose-a-toolchain).

### First build

Run these commands from the repository root. Replace the example path with the directory containing `bin\riscv-none-elf-gcc.exe`. Choose an exact ID from the list.

```powershell
$env:GNURISCV_TOOLCHAIN_PATH = 'C:\tools\xpack-riscv-none-elf-gcc-15.2.0-1'
.\mkf list-keyboards
.\mkf compile -kb keychron/q6_he_8k/ansi
```

Listing models requires only Python. The first compile uses the pinned `hpm_sdk/` in this checkout, creates `.venv` and installs Ninja and the SDK Python dependencies if missing. This may require network access. If [PowerShell blocks the script](#if-powershell-blocks-scripts), check the execution policy.

### Subsequent builds

Run the compile command from the repository root. No virtual environment activation is required.

```powershell
.\mkf compile -kb keychron/q6_he_8k/ansi
```

Add `-c` after `compile` for a clean rebuild. The script checks `GNURISCV_TOOLCHAIN_PATH`, then the cached toolchain, then `PATH`. Set the variable again when changing compilers or after deleting the cache if GCC is absent from `PATH`. Continue to [verify the build](#6-verify-the-build).

## 5. Build with CMake

This section is optional. If you used `mkf`, continue to [verify the build](#6-verify-the-build).

On Windows, first complete section 4 to prepare the Python environment. In the current PowerShell session, set the xPack path as shown there and run the following commands.

```powershell
$env:HPM_SDK_BASE = (Resolve-Path .\hpm_sdk).Path.Replace('\', '/')
$env:CMAKE_POLICY_VERSION_MINIMUM = '3.5'
Remove-Item Env:HPM_SDK_TOOLCHAIN_VARIANT -ErrorAction SilentlyContinue
$pythonExe = (Resolve-Path .venv/Scripts/python.exe).Path
$ninjaExe = (Resolve-Path .venv/Scripts/ninja.exe).Path
```

On Linux, WSL or macOS, complete the [shell setup](#configure-your-shell) in the current session, then run the following commands.

```sh
pythonExe="$PWD/.venv/bin/python"
ninjaExe="$(command -v ninja)"
```

**For xPack, keep `-DCUSTOM_TARGET_TRIPLET=riscv-none-elf`. For HPMicro, omit that option.** When changing boards, SDK paths or toolchains, add `--fresh` immediately after `cmake` in the configure command to discard the old cache.

Replace `keychron/q6_he_8k/ansi` with your keyboard ID. Run the build command only after configuration succeeds.

```text
cmake "-Dpython_exec:FILEPATH=$pythonExe" "-DCMAKE_MAKE_PROGRAM:FILEPATH=$ninjaExe" -S apps -B build -G Ninja -DBOARD=keychron_keyboard -DCMAKE_BUILD_TYPE=flash_xip -DCUSTOM_TARGET_TRIPLET=riscv-none-elf -DRV_ARCH=rv32imac_zicsr_zifencei -DKEYBOARD=keychron/q6_he_8k/ansi -DANALOG_TRAVEL_VARIANT=auto
cmake --build build --parallel
```

### Keyboard models and key travel curves

- Set `-DKEYBOARD=` to an ID from [keychron_config.h](apps/keychron/keyboard/keymap/keychron_config.h). Omitting the option reuses the cached ID. An empty value or a first build without a selection uses the default in the header.
- Keep `-DANALOG_TRAVEL_VARIANT=auto` to select the [key travel curve](apps/keychron/analog_matrix/analog_travel.c) for the model. If you set a fixed curve, restore `auto` when switching keyboards.
- After you edit LED coordinates in the selected `config.h`, the next Ninja build triggers CMake to regenerate `build/generated/rgb_matrix_center.h`.

## 6. Verify the build

1. Check the `Compiler` line from the build script. During CMake configuration, confirm that `Keyboard configuration` identifies the intended model and layout, for example `q6_he_8k/ansi/config.h`.
2. Check the `Firmware image` filename. Wait for the build to succeed. The scripts print the final `Firmware` path and size after checking that the `.bin` exists and is nonempty.
3. Use the exact `.bin` from that build. The output directory can contain files from other builds. A failed build can leave an older image there.

### Firmware filename

For the Q6 HE 8K US ANSI example, the output is `build/output/keychron_q6_he_8k_ansi_1060_v1.1.0.bin`.

| Filename component | Source |
| --- | --- |
| `keychron_q6_he_8k_ansi` | Build ID with slashes replaced by underscores |
| `1060` | USB PID from `KB_PRODUCT_ID` (`0x1060`), written as four uppercase hexadecimal digits |
| `v1.1.0` | Firmware version from `KB_DEVICE_VER` (`0x0110`) |

The `.bin`, `.elf`, `.map` and `.asm` files share the same base name. Rebuilding with the same ID, PID and version replaces the previous output. Save a copy first if you need both versions.

For a direct CMake build, check the image path and size after the build succeeds.

| Shell | Command |
| --- | --- |
| PowerShell | `Get-Item "build/output/$(Get-Content build/generated/app-name.txt).bin"` |
| Linux, WSL or macOS | `ls -l "build/output/$(cat build/generated/app-name.txt).bin"` |

### Flash size limit

For `flash_xip` builds, the [post-link check](apps/cmake/check_firmware.cmake) limits the complete binary to **642,048 bytes (627 KiB)**. The [flash map](apps/common/flash_map.h) places the image at `0x80000400`, the application at `0x80003000` and EEPROM at `0x8009D000`. The image includes the NOR configuration and boot header. CMake reports the remaining space before EEPROM and fails the build if the image is empty or oversized, removing the rejected `.bin`.

## 7. Flash the firmware

### Before flashing

**Firmware updates may erase saved settings, including calibration.** If the previous firmware had no layout CRC32 or the value changes, MKF [clears all saved settings at startup](#settings-retention) even if you used the physical button under the spacebar.

If you have custom settings you want to keep, connect the keyboard via USB in normal mode and open [Keychron Launcher](https://launcher.keychron.com/) **before entering BOOT mode**. Saving settings on the keyboard alone leaves them vulnerable to erasure.

- Where supported, export your [keymap](https://www.keychron.com/blogs/news/how-to-remap-a-key-on-launcher) and [macros](https://www.keychron.com/blogs/news/how-to-create-a-macro-on-launcher) to files on your computer.
- In **HE Mode**, open the **•••** menu for each [HE profile](https://www.keychron.com/blogs/news/how-to-manage-your-he-profile-on-launcher) you want to keep and choose **Export** if available.
- Take screenshots or note any other settings you want to restore, such as lighting or polling rate.

Exported files may omit some settings and calibration data. After flashing, check your settings and recalibrate the keyboard if needed.

### Check the USB PID

While the keyboard is running the original Keychron firmware in normal mode, find its USB product ID (PID) in your operating system's USB device information. Record it for future updates.

Compare the factory PID with the four hexadecimal digits immediately before `_v` in the [firmware filename](#firmware-filename). For example, `0x1060` matches `1060`. An unexpected difference can mean you selected the wrong build ID. Recheck your configuration before flashing. If you deliberately changed the PID in your custom firmware, you can ignore that difference.

### Enter BOOT mode

Disconnect the USB cable. Choose **one** method, then reconnect the cable while holding the indicated button or key.

- **Physical button under the spacebar** — Remove the spacebar keycap and hold the button underneath. This preserves settings on entry.
- **Esc** — Hold the Esc key. **This immediately erases all saved settings, including calibration, even if you stop before flashing.**

### Update the firmware

Open [Keychron MKF updater](https://launcher.keychron.com/mkf-updater/), select the verified `.bin` file and follow the updater's prompts. Use the file as built. No conversion is required.

## 8. Saved settings and recovery

### Settings retention

Entering BOOT mode and starting the new firmware are separate steps. The physical button preserves settings on entry. At startup, MKF checks whether it can reuse them.

| Action or condition | Keymap and custom settings | Calibration |
| --- | --- | --- |
| Enter BOOT mode with the physical button | Kept on entry | Kept on entry |
| Enter BOOT mode with Esc | Cleared immediately | Cleared immediately |
| First upgrade from firmware without a layout CRC32 | Reset to defaults | Cleared |
| Start MKF with a different [layout CRC32](#eeprom-layout-crc32) | Reset to defaults | Cleared |
| Start MKF with valid settings and a matching CRC32 | Kept | Kept |
| Change only the build date | Kept | Kept |
| Change only the default key assignments in `keymap.c` | Previous assignments kept | Kept |
| [Factory reset](#factory-reset) with Fn + J + Z | Reset to current firmware defaults | Kept |

### Testing changes to `keymap.c`

MKF loads the entire saved keymap, even if you never used Launcher. Swapping `KC_A` and `KC_B` in `keymap.c` leaves the layout CRC32 unchanged, so flashing alone can leave both keys in their old positions.

If the layout CRC32 matches, follow these steps to load the new defaults and keep calibration.

1. [Export or record any settings you want to keep](#before-flashing). The reset will clear your custom assignments.
2. Enter BOOT mode with the [physical button](#enter-boot-mode) and flash the new firmware.
3. Once the keyboard returns to normal mode, perform a [factory reset](#factory-reset).

Changes to callback code such as `process_record_user()` take effect after flashing without a keymap reset.

### Factory reset

In normal mode, hold **Fn**, then press **J** and **Z**. Hold all three keys for **more than three seconds** with no other keys pressed. The shortcut requires working firmware and a keymap that supports it.

This restores the current firmware's defaults and keeps the existing calibration and switch selection. It cannot recover calibration already erased during an upgrade or reinstall the original firmware.

### Firmware recovery

If the keyboard stops responding after a flash, disconnect USB and use the [physical button under the spacebar](#enter-boot-mode) to re-enter BOOT mode. Check a known working `.bin` for your keyboard and layout against the factory PID you recorded. Flash it with [Keychron MKF updater](https://launcher.keychron.com/mkf-updater/). If the updater cannot detect the keyboard, contact Keychron support.

### EEPROM layout CRC32

MKF stores a [CRC32 of the EEPROM layout](apps/services/eeconfig/eeconfig.c) in the last four bytes of logical EEPROM. It covers selected sizes, counts and offsets, including matrix dimensions and the number of keymap layers. The build date, default key assignments and saved values are excluded.

On startup, MKF reinitializes storage if the EEPROM configuration is disabled or the CRC32 is missing or different. It writes the new CRC32 after initialization. A matching CRC32 cannot detect corrupted settings or changes in field meaning that leave the checked values unchanged.

## 9. Troubleshooting

| Symptom | What to check |
| --- | --- |
| The old keymap is still active | Check that you edited the selected variant, then follow [testing changes to `keymap.c`](#testing-changes-to-keymapc). |
| The keyboard stops responding after flashing | Follow [firmware recovery](#firmware-recovery) using the physical button under the spacebar. |
| `could not find CMAKE_PROJECT_NAME in Cache` or missing Ninja | Check the first configuration error. Verify Ninja is installed for your platform, then repeat the build command with your keyboard ID. |
| Missing SDK or USB interfaces | Follow [the SDK check](#1-get-the-source). If using CMake directly, set `HPM_SDK_BASE` to the current checkout's `hpm_sdk` directory and configure with `--fresh`. |
| GCC or another tool is missing | Check that `gcc`, `g++`, `ar`, `ranlib`, `objcopy` and `objdump` share the same prefix in the toolchain's `bin` directory. Set `GNURISCV_TOOLCHAIN_PATH` explicitly and unset `HPM_SDK_TOOLCHAIN_VARIANT` when switching toolchains. |
| Python cannot import `yaml` | Activate the virtual environment and reinstall the SDK dependencies. If CMake selects another interpreter, add `-Dpython_exec:FILEPATH=<path-to-venv-python>` to the configure command. |
| CMake reports a cache mismatch after a move | The script refreshes the cache automatically. When invoking CMake directly, use `--fresh` or choose a new directory with `-B`. Reset the environment variables and recreate the virtual environment after moving the workspace. |
| The linker cannot resolve a path with spaces | Choose a workspace path without spaces or use the Windows script in section 4. |

### If PowerShell blocks scripts

Skip this section if the script runs. Review the script first and follow your organization's policy. Run `Get-ExecutionPolicy -List` in the shell you use for builds and note the original `CurrentUser` value.

**For one build**, run the following command. Use `pwsh.exe` for PowerShell 7.

```powershell
powershell.exe -NoProfile -ExecutionPolicy RemoteSigned -File .\mkf.ps1 compile -kb keychron/q6_he_8k/ansi
```

**For repeated builds**, you can set `RemoteSigned` once for your Windows account. This setting persists across sessions and applies to other scripts you run as well.

```powershell
Set-ExecutionPolicy -Scope CurrentUser -ExecutionPolicy RemoteSigned
Get-ExecutionPolicy
```

`RemoteSigned` allows unsigned local scripts. Files marked as downloaded from the internet may still require a trusted signature. Group Policy and process settings take precedence over `CurrentUser`. See [Microsoft's execution policy guide](https://learn.microsoft.com/en-us/powershell/module/microsoft.powershell.core/about/about_execution_policies).

To restore the previous setting, repeat the command with the original policy value. If it was `Undefined`, run the following command.

```powershell
Set-ExecutionPolicy -Scope CurrentUser -ExecutionPolicy Undefined
```
