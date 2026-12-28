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
| US ANSI | `0x1060` | 6 x 22 | [`keychron/q6_he_8k_us`](keychron_q6_he_8k_us.h) |
| UK ISO | `0x1061` | 6 x 22 | [`keychron/q6_he_8k_uk`](keychron_q6_he_8k_uk.h) |
| Japanese JIS | `0x1062` | 6 x 22 | [`keychron/q6_he_8k_jis`](keychron_q6_he_8k_jis.h) |
| V3 ANSI | `0x1063` | 6 x 22 | [`keychron/q6_he_8k_v3`](keychron_q6_he_8k_v3.h) |
| QNJY US ANSI | `0x1064` | 6 x 22 | [`keychron/q6_qnjy_he_8k_us`](keychron_q6_qnjy_he_8k_us.h) |

### Build

[Set up your build environment](../../../../../BUILD.md), then open a terminal in the repository root. Run only the command for your variant.

**Windows PowerShell**

```powershell
.\mkf compile -kb keychron/q6_he_8k_us
.\mkf compile -kb keychron/q6_he_8k_uk
.\mkf compile -kb keychron/q6_he_8k_jis
.\mkf compile -kb keychron/q6_he_8k_v3
.\mkf compile -kb keychron/q6_qnjy_he_8k_us
```

**Linux, WSL and macOS**

```sh
./mkf compile -kb keychron/q6_he_8k_us
./mkf compile -kb keychron/q6_he_8k_uk
./mkf compile -kb keychron/q6_he_8k_jis
./mkf compile -kb keychron/q6_he_8k_v3
./mkf compile -kb keychron/q6_qnjy_he_8k_us
```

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
