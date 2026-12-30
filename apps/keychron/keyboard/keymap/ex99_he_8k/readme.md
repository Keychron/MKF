# Keychron eX99 HE 8K

The Keychron eX99 HE 8K is a full-size magnetic keyboard. Supported configurations include Standard, QNJY.

[Build and flash MKF](#option-a-build-and-flash-firmware) or [customize settings in Keychron Launcher](#option-b-use-keychron-launcher).

* Keyboard maintainer: [Keychron](https://github.com/Keychron)
* Hardware supported: Keychron eX99 HE 8K (USB VID `0x3434`)
* Hardware availability:

## Option A: Build and flash firmware

### Choose a configuration

Each build ID links to its `config.h`. Matrix dimensions are rows by columns.

| Variant | USB PID | Matrix | Build ID | Keymap |
| --- | --- | --- | --- | --- |
| Standard | `0x045C` | 6 x 18 | [`keychron/ex99_he_8k/ansi`](ansi/config.h) | [`keymap.c`](ansi/keymap.c) |
| QNJY | `0x045D` | 6 x 18 | [`keychron/ex99_he_8k/ansi_qnjy`](ansi_qnjy/config.h) | [`keymap.c`](ansi_qnjy/keymap.c) |

### Build

[Set up your build environment](../../../../../BUILD.md). From the repository root, run only the command for your variant and platform.

**Windows PowerShell**

```powershell
.\mkf compile -kb keychron/ex99_he_8k/ansi
.\mkf compile -kb keychron/ex99_he_8k/ansi_qnjy
```

**Linux, WSL and macOS**

```sh
./mkf compile -kb keychron/ex99_he_8k/ansi
./mkf compile -kb keychron/ex99_he_8k/ansi_qnjy
```

### Edit the keymap

Edit the [keymap for your variant](#choose-a-configuration) and rebuild with the same command. Use [keyboard.c](keyboard.c) for [custom hooks](../../../../../README.md#customize-your-keyboard) shared across variants.

Saved key assignments can override new defaults after flashing. See [how to apply keymap changes](../../../../../BUILD.md#testing-changes-to-keymapc).

### Flash

**Firmware updates may [erase saved settings](../../../../../BUILD.md#settings-retention), including calibration.** Before entering BOOT mode, [export or record any custom settings you want to keep](../../../../../BUILD.md#before-flashing).

1. [Verify the build](../../../../../BUILD.md#6-verify-the-build) and compare the PID in the `.bin` filename with the keyboard's factory PID. Recheck the build ID if they differ unexpectedly.
2. [Enter BOOT mode](../../../../../BUILD.md#enter-boot-mode) with the physical button under the spacebar to avoid erasing settings on entry. **Using Esc clears all saved settings.**
3. [Flash the verified file](../../../../../BUILD.md#7-flash-the-firmware) with [Keychron MKF updater](https://launcher.keychron.com/mkf-updater/).

## Option B: Use Keychron Launcher

Connect the keyboard via USB in normal mode. Open [Keychron Launcher](https://launcher.keychron.com/) in Chrome or Edge to remap keys and adjust lighting and switch settings without flashing firmware.
