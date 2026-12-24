# Keychron Magnetic Keyboard Firmware (MKF)

MKF is the open-source firmware for supported Keychron magnetic keyboards. This repository includes keyboard configurations, drivers, board support and build tools.

[Build guide](BUILD.md) | [Supported models](apps/keychron/keyboard/keymap/keychron_config.h) | [Contributing](CONTRIBUTING.md) | [Changelog](CHANGELOG.md)

## Get the source

Clone MKF with its [HPM_SDK](https://github.com/Keychron/HPM_SDK) submodule. Git checks out the pinned revision in the local `hpm_sdk/` directory. If the SDK checkout fails, follow the [SDK check](BUILD.md#1-get-the-source).

```sh
git clone --recurse-submodules https://github.com/Keychron/MKF.git
cd MKF
git submodule status
```

## Build and update

1. Follow the [Linux, WSL and macOS setup](BUILD.md#3-linux-wsl-and-macos) or [Windows PowerShell setup](BUILD.md#4-native-windows-powershell). Run commands from the repository root.
2. List keyboard IDs and select the exact model, layout and hardware revision. The examples use `keychron/ex99_he_8k`.
3. [Verify the build](BUILD.md#verify-the-build), then open **[Keychron MKF updater](https://launcher.keychron.com/mkf-updater/)** and select the matching `build/output/demo.bin`.

**Windows PowerShell 5.1 or PowerShell 7** (see [first-time setup](BUILD.md#4-native-windows-powershell))

```powershell
.\mkf.ps1 list-keyboards
.\mkf.ps1 compile -kb keychron/ex99_he_8k
```

**Linux, WSL and macOS**

```sh
./mkf list-keyboards
./mkf compile -kb keychron/ex99_he_8k
```

## Source layout

| Task | Start here |
| --- | --- |
| Find keyboard IDs and model headers | [keychron_config.h](apps/keychron/keyboard/keymap/keychron_config.h) |
| Inspect the firmware sources | [Application](apps/) |
| Check build options and dependencies | [Application CMakeLists.txt](apps/CMakeLists.txt) |
| Review board configuration | [Keyboard board configuration](boards/keychron_keyboard) |
| Find the keyboard model listing script | [Build tools](apps/tool) |
| Browse shell and USB support | [CherryShell](middleware/cherrysh) and [CherryUSB in the SDK](https://github.com/Keychron/HPM_SDK/tree/main/middleware/cherryusb) |

Hardware schematics, PCB projects, bills of materials and manufacturing files are excluded.

## Update an existing checkout

Save any local changes first. On a tracking branch, run `git pull --ff-only`, then `git submodule update --init --recursive`. See [troubleshooting](BUILD.md#7-troubleshooting) if the SDK changes.

## License

Keychron MKF uses the [GNU General Public License v3.0](LICENSE). Original application code in [`apps/`](apps/) is licensed under GPL-3.0-or-later unless a file specifies other terms.
