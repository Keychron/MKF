# Keychron Q2 HE 8K

![Keychron Q2 HE 8K](./keyboard.jpg)

The Keychron Q2 HE 8K is a 65% magnetic keyboard. Supported configurations include US ANSI, V2 ANSI.

[Build and flash MKF](#option-a-build-and-flash-firmware) or [customize settings in Keychron Launcher](#option-b-use-keychron-launcher).

* Keyboard maintainer: [Keychron](https://github.com/Keychron)
* Hardware supported: Keychron Q2 HE 8K (USB VID `0x3434`)
* Hardware availability: [Keychron Q2 HE 8K](https://www.keychron.com/products/keychron-q2-he-8k-magnetic-switch-keyboard)

## Option A: Build and flash firmware

### Choose a configuration

Each build ID links to its configuration header. Matrix dimensions are rows by columns.

| Variant | USB PID | Matrix | Build ID |
| --- | --- | --- | --- |
| US ANSI | `0x1020` | 5 x 16 | [`keychron/q2_he_8k/ansi`](ansi/config.h) |
| V2 ANSI | `0x1023` | 5 x 16 | [`keychron/q2_he_8k/ansi_v2`](ansi_v2/config.h) |

### Build

[Set up your build environment](../../../../../BUILD.md), then open a terminal in the repository root. Run only the command for your variant.

**Windows PowerShell**

```powershell
.\mkf compile -kb keychron/q2_he_8k/ansi
.\mkf compile -kb keychron/q2_he_8k/ansi_v2
```

**Linux, WSL and macOS**

```sh
./mkf compile -kb keychron/q2_he_8k/ansi
./mkf compile -kb keychron/q2_he_8k/ansi_v2
```

### Edit the keymap

Edit the keymap for your build ID in [ansi/keymap.c](ansi/keymap.c), [ansi_v2/keymap.c](ansi_v2/keymap.c). Rebuild with the same command after editing. Each layout keeps its hardware settings in the adjacent `config.h`.

Add layout-specific callbacks such as `process_record_user()` to `keymap.c`. Put shared behavior in [keyboard.c](keyboard.c). Define each callback only once per build. See the [hook declarations](../../user_hooks.h).

Saved Launcher assignments override the defaults in `keymap.c` while the firmware considers them valid. A change in the build date of `via.c` resets key assignments and layout options on startup. [Back up your settings before flashing](../../../../../BUILD.md#entering-boot-mode).

### Flash

1. [Verify the build](../../../../../BUILD.md#verify-the-build) and locate the `.bin` file printed by the build script. Compare its PID with the factory PID before flashing. If you deliberately changed the PID, you can ignore that difference.
2. Choose how to enter [BOOT mode](../../../../../BUILD.md#entering-boot-mode).
   - **Esc key** — Disconnect the USB cable, hold down **Esc**, and reconnect the cable. Entering BOOT mode this way **clears all saved keyboard settings**.
   - **Physical button under the spacebar** — Disconnect the USB cable and remove the spacebar keycap. Hold down the physical button under the spacebar and reconnect the cable. Entering BOOT mode this way does not erase saved settings.
3. Open [Keychron MKF updater](https://launcher.keychron.com/mkf-updater/) and select the verified `.bin` file. See the [flashing instructions](../../../../../BUILD.md#6-flash-the-firmware) for details.

## Option B: Use Keychron Launcher

For key remapping, lighting and switch settings, use [Keychron Launcher](https://launcher.keychron.com/) without building or flashing firmware.

1. Connect the keyboard via USB in normal mode.
2. Open Launcher in a current version of Chrome or Edge. Select your keyboard and allow the browser to connect.
3. Choose a key or layer to edit. For magnetic switches, open **HE Mode** to adjust the actuation point or Rapid Trigger where supported.
