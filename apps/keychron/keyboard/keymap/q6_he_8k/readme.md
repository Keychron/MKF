# Keychron Q6 HE 8K

![Keychron Q6 HE 8K](./keyboard.jpg)

The Keychron Q6 HE 8K is a full-size magnetic keyboard. Supported configurations include US ANSI, UK ISO, Japanese JIS, V3 ANSI, QNJY US ANSI.

[Build and flash MKF](#option-a-build-and-flash-firmware) or [customize settings in Keychron Launcher](#option-b-use-keychron-launcher).

* Keyboard maintainer: [Keychron](https://github.com/Keychron)
* Hardware supported: Keychron Q6 HE 8K (USB VID `0x3434`)
* Hardware availability: [Keychron Q6 HE 8K](https://www.keychron.com/products/keychron-q6-he-8k-magnetic-switch-keyboard)

## Option A: Build and flash firmware

### Choose a configuration

Each build ID links to its configuration header. Matrix dimensions are rows by columns.

| Variant | USB PID | Matrix | Build ID |
| --- | --- | --- | --- |
| US ANSI | `0x1060` | 6 x 22 | [`keychron/q6_he_8k/ansi`](ansi/config.h) |
| UK ISO | `0x1061` | 6 x 22 | [`keychron/q6_he_8k/iso`](iso/config.h) |
| Japanese JIS | `0x1062` | 6 x 22 | [`keychron/q6_he_8k/jis`](jis/config.h) |
| V3 ANSI | `0x1063` | 6 x 22 | [`keychron/q6_he_8k/ansi_v3`](ansi_v3/config.h) |
| QNJY US ANSI | `0x1064` | 6 x 22 | [`keychron/q6_he_8k/ansi_qnjy`](ansi_qnjy/config.h) |

### Build

[Set up your build environment](../../../../../BUILD.md), then open a terminal in the repository root. Run only the command for your variant.

**Windows PowerShell**

```powershell
.\mkf compile -kb keychron/q6_he_8k/ansi
.\mkf compile -kb keychron/q6_he_8k/iso
.\mkf compile -kb keychron/q6_he_8k/jis
.\mkf compile -kb keychron/q6_he_8k/ansi_v3
.\mkf compile -kb keychron/q6_he_8k/ansi_qnjy
```

**Linux, WSL and macOS**

```sh
./mkf compile -kb keychron/q6_he_8k/ansi
./mkf compile -kb keychron/q6_he_8k/iso
./mkf compile -kb keychron/q6_he_8k/jis
./mkf compile -kb keychron/q6_he_8k/ansi_v3
./mkf compile -kb keychron/q6_he_8k/ansi_qnjy
```

### Edit the keymap

Each build ID selects one directory. Edit the `keymap.c` for your layout and build it with the same command above. No separate keymap selection is needed.

| Layout | Keymap |
| --- | --- |
| US ANSI | [ansi/keymap.c](ansi/keymap.c) |
| UK ISO | [iso/keymap.c](iso/keymap.c) |
| Japanese JIS | [jis/keymap.c](jis/keymap.c) |
| V3 ANSI | [ansi_v3/keymap.c](ansi_v3/keymap.c) |
| QNJY US ANSI | [ansi_qnjy/keymap.c](ansi_qnjy/keymap.c) |

- Edit `MAC_BASE`, `MAC_FN`, `WIN_BASE` or `WIN_FN` to change a layer. Keep the matrix and USB settings in the adjacent `config.h`.
- Add callbacks such as `process_record_user()` to the same `keymap.c` for layout-specific behavior. See [hook declarations](../../user_hooks.h). Handle both press and release events. Return `false` to consume the event or `true` to continue normal processing. Avoid blocking the keyboard task.
- Use [keyboard.c](keyboard.c) for shared behavior and encoder settings across all five configurations. Define each callback only once per build.

Launcher assignments saved in EEPROM take precedence over compiled keymaps. Flashing with the button under the spacebar preserves those assignments. Back up your settings before using Esc to restore compiled defaults. **Entering BOOT mode with Esc clears all saved settings.**

### Flash

1. [Verify the build](../../../../../BUILD.md#verify-the-build) and locate the `.bin` file printed by the build script. Compare its PID with the factory PID before flashing. If you deliberately changed the PID, you can ignore that difference.
2. Choose how to enter [BOOT mode](../../../../../BUILD.md#entering-boot-mode).
   - **Esc key** — Disconnect the USB cable, hold down **Esc**, and reconnect the cable. Entering BOOT mode this way **clears all saved keyboard settings**.
   - **Physical button under the spacebar** — Disconnect the USB cable and remove the spacebar keycap. Hold down the physical button under the spacebar and reconnect the cable. Entering BOOT mode this way **preserves all saved keyboard settings**.
3. Open [Keychron MKF updater](https://launcher.keychron.com/mkf-updater/) and select the verified `.bin` file. See the [flashing instructions](../../../../../BUILD.md#6-flash-the-firmware) for details.

## Option B: Use Keychron Launcher

For key remapping, lighting and switch settings, use [Keychron Launcher](https://launcher.keychron.com/) without building or flashing firmware.

1. Connect the keyboard via USB in normal mode.
2. Open Launcher in a current version of Chrome or Edge. Select your keyboard and allow the browser to connect.
3. Choose a key or layer to edit. For magnetic switches, open **HE Mode** to adjust the actuation point or Rapid Trigger where supported.
