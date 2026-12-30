# Keychron Q1 HE 8K

![Keychron Q1 HE 8K](./keyboard.jpg)

The Keychron Q1 HE 8K is a 75% magnetic keyboard. Supported configurations include US ANSI, V2 ANSI, UK ISO, Japanese JIS, Brazilian ABNT2.

[Build and flash MKF](#option-a-build-and-flash-firmware) or [customize settings in Keychron Launcher](#option-b-use-keychron-launcher).

* Keyboard maintainer: [Keychron](https://github.com/Keychron)
* Hardware supported: Keychron Q1 HE 8K (USB VID `0x3434`)
* Hardware availability: [Keychron Q1 HE 8K](https://www.keychron.com/products/keychron-q1-he-8k-magnetic-switch-keyboard)

## Option A: Build and flash firmware

### Choose a configuration

Each build ID links to its `config.h`. Matrix dimensions are rows by columns.

| Variant | USB PID | Matrix | Build ID | Keymap |
| --- | --- | --- | --- | --- |
| US ANSI | `0x1010` | 6 x 16 | [`keychron/q1_he_8k/ansi`](ansi/config.h) | [`keymap.c`](ansi/keymap.c) |
| V2 ANSI | `0x1016` | 6 x 16 | [`keychron/q1_he_8k/ansi_v2`](ansi_v2/config.h) | [`keymap.c`](ansi_v2/keymap.c) |
| UK ISO | `0x1011` | 6 x 16 | [`keychron/q1_he_8k/iso`](iso/config.h) | [`keymap.c`](iso/keymap.c) |
| Japanese JIS | `0x1012` | 6 x 16 | [`keychron/q1_he_8k/jis`](jis/config.h) | [`keymap.c`](jis/keymap.c) |
| Brazilian ABNT2 | `0x1013` | 6 x 16 | [`keychron/q1_he_8k/abnt2`](abnt2/config.h) | [`keymap.c`](abnt2/keymap.c) |

### Build

[Set up your build environment](../../../../../BUILD.md). From the repository root, run only the command for your variant and platform.

**Windows PowerShell**

```powershell
.\mkf compile -kb keychron/q1_he_8k/ansi
.\mkf compile -kb keychron/q1_he_8k/ansi_v2
.\mkf compile -kb keychron/q1_he_8k/iso
.\mkf compile -kb keychron/q1_he_8k/jis
.\mkf compile -kb keychron/q1_he_8k/abnt2
```

**Linux, WSL and macOS**

```sh
./mkf compile -kb keychron/q1_he_8k/ansi
./mkf compile -kb keychron/q1_he_8k/ansi_v2
./mkf compile -kb keychron/q1_he_8k/iso
./mkf compile -kb keychron/q1_he_8k/jis
./mkf compile -kb keychron/q1_he_8k/abnt2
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
