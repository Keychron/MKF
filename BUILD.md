# Keychron Magnetic Keyboard Firmware - Build Guide

Run `./mkf` on Linux, WSL and macOS or `.\mkf` in Windows PowerShell 5.1 or PowerShell 7 on Windows. PowerShell resolves `.\mkf` to `.\mkf.ps1`. Both scripts build firmware for the keyboard ID you select.

| Host | Steps |
| --- | --- |
| Linux, WSL or macOS | [Choose a toolchain](#2-choose-a-toolchain), [set up and build](#3-linux-wsl-and-macos), then [verify](#verify-the-build). |
| Native Windows | [Choose xPack](#2-choose-a-toolchain), [build with PowerShell](#4-native-windows-powershell), then [verify](#verify-the-build). |

**Table of contents**

1. [Get the source](#1-get-the-source)
2. [Choose a toolchain](#2-choose-a-toolchain)
3. [Linux, WSL and macOS](#3-linux-wsl-and-macos)
4. [Native Windows PowerShell](#4-native-windows-powershell)
5. [Build with CMake](#5-build-with-cmake)
6. [Flash the firmware](#6-flash-the-firmware)
7. [Troubleshooting](#7-troubleshooting)

## 1. Get the source

Follow the [clone instructions](README.md#get-the-source). Run all commands from the repository root, alongside `apps/` and `hpm_sdk/`. On WSL, keep the checkout in the Linux file system and use a Linux toolchain.

```sh
git submodule status
git ls-tree HEAD hpm_sdk
git -C hpm_sdk rev-parse HEAD
```

The SDK commit must match the ID recorded by the main repository. For an initialized submodule, the status line starts with a space. A leading `-` means the SDK is missing and `+` indicates a different revision. Once the SDK remote is accessible, save any SDK changes and run `git submodule update --init --recursive` to restore the pinned version. The stock HPM SDK v1.5.0 lacks required CherryUSB interfaces.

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

Adjust the toolchain path to match the extracted directory. Enable only one `export GNURISCV_TOOLCHAIN_PATH` line. The example selects HPMicro GCC. For xPack, comment out the HPMicro line and uncomment the xPack line.

```sh
export HPM_SDK_BASE="$(cd ./hpm_sdk && pwd -P)"
export GNURISCV_TOOLCHAIN_PATH="$HOME/tools/rv32imac_zicsr_zifencei_multilib_b_ext-linux"
# export GNURISCV_TOOLCHAIN_PATH="$HOME/tools/xpack-riscv-none-elf-gcc-15.2.0-1"
unset HPM_SDK_TOOLCHAIN_VARIANT
export CMAKE_POLICY_VERSION_MINIMUM=3.5

python3 -m venv .venv
. .venv/bin/activate
python -m pip install -r "$HPM_SDK_BASE/scripts/requirements.txt"
cmake --version
ninja --version
```

In each new shell, run `. .venv/bin/activate` to reactivate the virtual environment. Set the environment variables again for a new build directory, when changing toolchains or when using CMake 4.x. The `CMAKE_POLICY_VERSION_MINIMUM=3.5` setting lets CMake 4.x configure older SDK projects.

### Build the application

```sh
./mkf list-keyboards
./mkf compile -kb keychron/q6_he_8k/ansi
```

Listing keyboard IDs requires only Python 3. When the build starts, check the path on the `Compiler` line. The example writes the application image to `build/output/keychron_q6_he_8k_ansi_1060_v1.1.0.bin`. If the script lacks execute permission, invoke it with `sh ./mkf`.

- To switch keyboards, pass any ID from the list to `-kb`, for example `keychron/q3_he_8k/ansi_v3`. The build selects the key travel curve for that model.
- For a clean build, run `./mkf compile -c -kb keychron/q6_he_8k/ansi`. The `-c` option removes build outputs and keeps a valid configuration.
- To switch toolchains, update `GNURISCV_TOOLCHAIN_PATH` and repeat the build command. The script runs `cmake --fresh` when the project, build directory, SDK or toolchain path changes. Otherwise, it builds incrementally.
- Both scripts check the selected keyboard ID, CMake version and pinned SDK revision before configuring. On Unix, setting `HPM_SDK_BASE` to an external SDK directory explicitly bypasses the submodule check. Verify its compatibility before building. For the toolchain, the script checks `GNURISCV_TOOLCHAIN_PATH`, then the build cache, then `PATH`.
- The SDK uses `riscv32-unknown-elf` by default. For xPack the script passes `-DCUSTOM_TARGET_TRIPLET=riscv-none-elf`.

Maintainers can run [Check Linux and macOS builds](.github/workflows/check-unix-builds.yml) manually in GitHub Actions to verify a clean EX99 build and an incremental rebuild on both platforms.

## 4. Native Windows PowerShell

Use Windows PowerShell 5.1 or PowerShell 7. For WSL, follow [section 3](#3-linux-wsl-and-macos). Install Git for Windows, CMake and Python with the `py` launcher or a working `python.exe` on PATH. Extract the Windows xPack toolchain from [section 2](#2-choose-a-toolchain).

### First build

Run these commands from the repository root. Replace the example path with the directory containing `bin\riscv-none-elf-gcc.exe`. Choose an exact ID from the list.

```powershell
$env:GNURISCV_TOOLCHAIN_PATH = 'C:\tools\xpack-riscv-none-elf-gcc-15.2.0-1'
.\mkf list-keyboards
.\mkf compile -kb keychron/q6_he_8k/ansi
```

Listing models requires only Python. The first compile creates `.venv` and installs Ninja and the SDK Python dependencies with pip if missing. This may require network access. The script checks the pinned revision and builds directly with `hpm_sdk/`. If you previously set `HPM_SDK_BASE` manually, update it to the SDK in this checkout.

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

### Subsequent builds

Run just the compile command in a new session. The script checks `GNURISCV_TOOLCHAIN_PATH`, then the cached toolchain, then PATH. Set the variable again when changing compilers or after deleting the cache if GCC is absent from PATH. Python and Ninja are selected by full path. No virtual environment activation is required.

```powershell
.\mkf compile -kb keychron/q6_he_8k/ansi
```

Add `-c` after `compile` for a clean rebuild. The script refreshes incomplete or mismatched CMake caches, stops on configuration errors and prints the firmware path after a successful build. Continue to [verify the build](#verify-the-build).

## 5. Build with CMake

This optional workflow is for direct CMake use. Both build scripts already configure and compile the application.

On Windows, first complete section 4 to prepare the Python environment. In the current PowerShell session, set the xPack path as shown there and run the following commands.

```powershell
$env:HPM_SDK_BASE = (Resolve-Path .\hpm_sdk).Path.Replace('\', '/')
$env:CMAKE_POLICY_VERSION_MINIMUM = '3.5'
Remove-Item Env:HPM_SDK_TOOLCHAIN_VARIANT -ErrorAction SilentlyContinue
$pythonExe = (Resolve-Path .venv/Scripts/python.exe).Path
$ninjaExe = (Resolve-Path .venv/Scripts/ninja.exe).Path
```

On Linux, WSL or macOS, complete the shell setup in section 3, then run `pythonExe="$PWD/.venv/bin/python"` and `ninjaExe="$(command -v ninja)"`.

**For xPack, keep `-DCUSTOM_TARGET_TRIPLET=riscv-none-elf`. For HPMicro, omit that option.** When switching to the new board name (`keychron_keyboard`), changing the SDK or changing toolchains, add `--fresh` immediately after `cmake` in the configure command.

Replace `keychron/q6_he_8k/ansi` with your keyboard ID. Run the build command only after configuration succeeds.

```text
cmake "-Dpython_exec:FILEPATH=$pythonExe" "-DCMAKE_MAKE_PROGRAM:FILEPATH=$ninjaExe" -S apps -B build -G Ninja -DBOARD=keychron_keyboard -DCMAKE_BUILD_TYPE=flash_xip -DCUSTOM_TARGET_TRIPLET=riscv-none-elf -DRV_ARCH=rv32imac_zicsr_zifencei -DKEYBOARD=keychron/q6_he_8k/ansi -DANALOG_TRAVEL_VARIANT=auto
cmake --build build --parallel
```

### Keyboard models and key travel curves

Browse the [keyboard directory](apps/keychron/keyboard/keymap/) to find the build ID and USB PID for each variant. Each product folder contains a shared `readme.md`, `keyboard.c` and `keyboard.h`. Each layout or version has its own `config.h` and `keymap.c`. For example, the [Q6 HE 8K folder](apps/keychron/keyboard/keymap/q6_he_8k/readme.md) covers US, UK, JIS, V3 and QNJY builds.

- Set `-DKEYBOARD=` to a model defined in [keychron_config.h](apps/keychron/keyboard/keymap/keychron_config.h). For example, `keychron/q3_he_8k/ansi_v3` selects `KEYCHRON_Q3_HE_8K_ANSI_V3`. Omitting the option reuses the cached model. On the first configuration without a selection, or if you pass an empty value, the build uses the header's default model.
- `-DANALOG_TRAVEL_VARIANT=auto` selects a [key travel curve](apps/keychron/analog_matrix/analog_travel.c) for the model. If you previously set a fixed curve, restore `auto` when changing keyboards.
- When you edit the LED coordinates in the selected model header, the next Ninja build triggers CMake to regenerate `generated/rgb_matrix_center.h`.

Select the layout with the final part of the build ID, such as `keychron/q6_he_8k/ansi` or `keychron/q6_he_8k/iso`. [Edit the corresponding keymap](apps/keychron/keyboard/keymap/q6_he_8k/readme.md#edit-the-keymap) and use the same build command after making changes.

### Verify the build

Check the `Keyboard configuration` and `Firmware image` lines during configuration. Both scripts and the CMake commands above write `.bin`, `.elf`, `.map` and `.asm` files with the same base name to `build/output/`.

For example, `keychron/q6_he_8k/ansi` with `KB_PRODUCT_ID` set to `0x1060` and `KB_DEVICE_VER` set to `0x0110` produces `keychron_q6_he_8k_ansi_1060_v1.1.0.bin`. The keyboard ID uses underscores in place of slashes. The USB PID uses four uppercase hexadecimal digits, and the version follows the keyboard's HID reporting format.

The scripts read the base name from `build/generated/app-name.txt` and check that the corresponding image exists and is nonempty before printing its path and size. For a manual build, check the file after CMake succeeds. An incremental build with no changes can reuse the previous file.

Images for different keyboard IDs can coexist in `build/output/`. If you rebuild with the same keyboard ID, PID and version, the new image replaces the previous one. Save a copy first if you need both. When flashing, use the path printed by the latest successful build.

| Shell | Check the firmware |
| --- | --- |
| PowerShell | `Get-Item "build/output/$(Get-Content build/generated/app-name.txt).bin"` |
| Linux, WSL or macOS | `ls -l "build/output/$(cat build/generated/app-name.txt).bin"` |

### Flash size limit

For `flash_xip` builds, CMake checks the complete binary after linking. The updater writes from `0x80000400`, including the NOR configuration and boot header before the application at `0x80003000`. EEPROM starts at `0x8009D000`, so the maximum binary size is 642,048 bytes (627 KiB). The build reports the remaining space. An empty or oversized image fails the build and is removed from the output directory.

## 6. Flash the firmware

If your keyboard is still running the original Keychron firmware, look up its USB product ID (PID) in your operating system's USB device information before entering BOOT mode. Compare the factory PID with the four hexadecimal digits immediately before `_v` in the generated filename. For example, USB PID `0x1060` corresponds to `1060` in `keychron_q6_he_8k_ansi_1060_v1.1.0.bin`.

An unexpected PID mismatch may mean you selected the wrong build configuration. Recheck your selection before flashing. If you intentionally changed the PID in your custom firmware, you can ignore the difference.

### Entering BOOT mode

Back up your settings before flashing. Both methods below start the bootloader. What happens on the next startup also depends on the firmware you flash.

Saved Launcher assignments override the defaults in `keymap.c` while the firmware considers them valid. MKF compares the stored date with the date when `via.c` was compiled. A mismatch resets key assignments, encoder mappings and layout options to the compiled defaults, even if you used the physical button.

- **Esc key** — Disconnect the USB cable, hold down **Esc**, and reconnect the cable. Entering BOOT mode this way **clears all saved keyboard settings**.
- **Physical button under the spacebar** — Disconnect the USB cable and remove the spacebar keycap. Hold down the physical button under the spacebar and reconnect the cable. Entering BOOT mode this way does not erase saved settings.

### Updating the firmware

Once the keyboard is in BOOT mode, open **[Keychron MKF updater](https://launcher.keychron.com/mkf-updater/)** and select the verified `.bin` file. No conversion is required.

### Reset or recover the keyboard

- **To restore the current firmware's defaults**, hold **Fn + J + Z** together for more than three seconds in normal mode with no other keys pressed. This clears custom settings. It does not reinstall the original firmware. The shortcut requires a working firmware and keymap that support it.
- **If the keyboard stops responding after a flash**, disconnect USB, then use the [physical button under the spacebar](#entering-boot-mode) to re-enter BOOT mode. In Keychron MKF updater, flash a known working `.bin` for your keyboard and layout. Use the factory PID you recorded before flashing to check the file. If the updater cannot detect the keyboard, contact Keychron support.

## 7. Troubleshooting

| Symptom | What to check |
| --- | --- |
| `could not find CMAKE_PROJECT_NAME in Cache` or missing Ninja | A previous configuration failed. Run `.\mkf compile -kb keychron/q6_he_8k/ansi` with your model ID. If configuration fails again, check the first error above the build message. |
| Missing SDK or USB interfaces | Follow [the SDK check](#1-get-the-source). If using CMake directly, set `HPM_SDK_BASE` to the current checkout's `hpm_sdk` directory and configure with `--fresh`. |
| GCC or another tool is missing | Check that `gcc`, `g++`, `ar`, `ranlib`, `objcopy` and `objdump` share the same prefix in the toolchain's `bin` directory. Set `GNURISCV_TOOLCHAIN_PATH` explicitly and unset `HPM_SDK_TOOLCHAIN_VARIANT` when switching toolchains. |
| Python cannot import `yaml` | Activate the virtual environment and reinstall the SDK dependencies. If CMake selects another interpreter, add `-Dpython_exec:FILEPATH=<path-to-venv-python>` to the configure command. |
| CMake reports a cache mismatch after a move | The script refreshes the cache automatically. When invoking CMake directly, use `--fresh` or choose a new directory with `-B`. Reset the environment variables and recreate the virtual environment after moving the workspace. |
| The linker cannot resolve a path with spaces | Choose a workspace path without spaces or use the Windows script in section 4. |
