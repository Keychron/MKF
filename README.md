# Keychron Magnetic Keyboard Firmware (MKF)

MKF is the open-source firmware for supported Keychron magnetic keyboards. This repository includes keyboard configurations, drivers, board support and build tools.

[Build guide](BUILD.md) | [Supported models](apps/keychron/keyboard/keymap/) | [Contributing](CONTRIBUTING.md) | [Changelog](CHANGELOG.md)

## Get the source

Clone MKF with its [HPM_SDK](https://github.com/Keychron/HPM_SDK) submodule. Git checks out the pinned revision in the local `hpm_sdk/` directory. If the SDK checkout fails, follow the [SDK check](BUILD.md#1-get-the-source).

```sh
git clone --recurse-submodules https://github.com/Keychron/MKF.git
cd MKF
git submodule status
```

## Build and update

1. Follow the [Linux, WSL and macOS setup](BUILD.md#3-linux-wsl-and-macos) or [Windows PowerShell setup](BUILD.md#4-native-windows-powershell). Run commands from the repository root.
2. List keyboard IDs and build the firmware for your model and layout. The examples below use the Keychron Q6 HE 8K with the US ANSI layout (`keychron/q6_he_8k/ansi`).
3. [Verify the build](BUILD.md#verify-the-build). Check the keyboard configuration and the `.bin` path printed by the build script, for example `build/output/keychron_q6_he_8k_ansi_1060_v1.1.0.bin`.
4. [Flash the firmware](BUILD.md#6-flash-the-firmware). Open **[Keychron MKF updater](https://launcher.keychron.com/mkf-updater/)** and select the verified `.bin` file.

Entering [BOOT mode](BUILD.md#entering-boot-mode) with **Esc** clears all saved keyboard settings. The **physical button under the spacebar** enters BOOT mode without erasing settings. New firmware can still reset settings on startup. Back up your settings before flashing.

**Before flashing**, compare the USB product ID (PID) in the generated filename (`1060` in this example) with the PID reported by the original Keychron firmware. If they differ unexpectedly, recheck your build configuration. If you intentionally changed the PID in your custom firmware, you can ignore the difference.

**Windows PowerShell 5.1 or PowerShell 7** (see [first-time setup](BUILD.md#4-native-windows-powershell))

```powershell
.\mkf list-keyboards
.\mkf compile -kb keychron/q6_he_8k/ansi
```

**Linux, WSL and macOS**

```sh
./mkf list-keyboards
./mkf compile -kb keychron/q6_he_8k/ansi
```

## Customize your keyboard

Find your model in the [keyboard directory](apps/keychron/keyboard/keymap/) and choose the layout that matches your keyboard. For example, the [Q6 HE 8K](apps/keychron/keyboard/keymap/q6_he_8k/readme.md#edit-the-keymap) uses the following files for US ANSI.

| File | What to edit |
| --- | --- |
| [ansi/keymap.c](apps/keychron/keyboard/keymap/q6_he_8k/ansi/keymap.c) | Key assignments and behavior specific to this layout |
| [ansi/config.h](apps/keychron/keyboard/keymap/q6_he_8k/ansi/config.h) | Hardware settings, USB identifiers and matrix mapping |
| [keyboard.c](apps/keychron/keyboard/keymap/q6_he_8k/keyboard.c) | Encoder settings and behavior shared across layouts |
| [keyboard.h](apps/keychron/keyboard/keymap/q6_he_8k/keyboard.h) | Declarations shared across layouts |

To handle key presses and releases, implement `process_record_user()` in either `keymap.c` or `keyboard.c`. Define each [hook](apps/keychron/keyboard/user_hooks.h) only once per build. Rebuild with the same keyboard ID after editing.

For example, add this hook to the selected layout's `keymap.c` to ignore Caps Lock presses and releases. Return `true` for other keys so normal processing continues.

```c
bool process_record_user(uint16_t keycode, keyrecord_t *record)
{
    (void)record;
    return keycode != KC_CAPS_LOCK;
}
```

Saved Launcher assignments override the defaults in `keymap.c` while the firmware considers them valid. If the build date of `via.c` changes, the firmware resets key assignments and layout options on startup. To apply new defaults when saved assignments still take precedence, [reset the keyboard](BUILD.md#reset-or-recover-the-keyboard).

## Source layout

| Task | Start here |
| --- | --- |
| Find keyboard IDs, PIDs and configuration headers | [Keyboard directory](apps/keychron/keyboard/keymap/) |
| See how a build ID selects a header | [keychron_config.h](apps/keychron/keyboard/keymap/keychron_config.h) |
| Inspect the firmware sources | [Application](apps/) |
| Check build options and dependencies | [Application CMakeLists.txt](apps/CMakeLists.txt) |
| Review board configuration | [Keyboard board configuration](boards/keychron_keyboard) |
| Find the keyboard model listing script | [Build tools](apps/tool) |
| Browse shell and USB support | [CherryShell](middleware/cherrysh) and [CherryUSB in the SDK](https://github.com/Keychron/HPM_SDK/tree/main/middleware/cherryusb) |

Hardware schematics, PCB projects, bills of materials and manufacturing files are excluded.

## Update an existing checkout

Save any local changes first. On a tracking branch, run `git pull --ff-only`, then `git submodule update --init --recursive`. See [troubleshooting](BUILD.md#7-troubleshooting) if the SDK changes.

## Case study: Keychron Q6 HE 8K

The [Keychron Q6 HE 8K](apps/keychron/keyboard/keymap/q6_he_8k/readme.md) runs MKF. RTINGS bought one at retail and ran it through its keyboard test bench. These are the numbers it published on June 16, 2026.

| Measurement | Result | Conditions |
| --- | --- | --- |
| Raw Performance | 9.3 | RTINGS score out of 10 |
| Gaming | 8.9 | RTINGS score out of 10 |
| Single-key latency | 1.4 ms | Wired, 8000 Hz |
| Multi-key latency | 1.5 ms | Wired, 8000 Hz |
| Effective update rate | 8000 Hz | USB polling rate 8000 Hz |
| Minimum step depth | 0.01 mm | Adjustable input granularity score: 8.8 |

Scores and measurements are from RTINGS.com (test methodology v1.4.3). Latency was measured with 0.10 mm actuation and 0.01 mm Rapid Trigger. See the [full review at RTINGS](https://www.rtings.com/keyboard/reviews/keychron/q6-q1-q3-q16-etc-he-8k).

RTINGS tested the full-size Q6 HE 8K, the model with the most keys in the series. Models with fewer keys have less to scan on each pass, so in theory they can scan faster and respond with lower latency.

## In competition: Legacy

Legacy is a Brazilian Counter-Strike 2 team and Keychron's official CS2 peripherals partner. The keyboard the team competes on is the Keychron Q3 HE 8K, and it runs MKF.

| Record | Result | Period |
| --- | --- | --- |
| HLTV world ranking | Top 10 | October 2026 |
| Valve world ranking, peak | No. 2 | 2026 |
| International titles | 3 | Since 2025 |

In a professional match, a missed input or a keyboard fault costs rounds, so what a team plays on is a test of stability as much as speed. Legacy has worn the Keychron name on its jersey since October 2026. The ranking and titles above are the team's own record and include results from before the partnership. See the [Keychron × Legacy page](https://www.keychron.com/pages/keychron-legacy).

## Acknowledgments

MKF builds on code from [QMK Firmware](https://github.com/qmk/qmk_firmware), including key processing, debounce, RGB matrix, VIA support, haptic and encoder handling, and EEPROM wear leveling. The original authors' copyright notices are kept in the source files. Thank you to the QMK community and everyone who has contributed to it.

## License

Keychron MKF uses the [GNU General Public License v3.0](LICENSE). Original application code in [`apps/`](apps/) is licensed under GPL-3.0-or-later unless a file specifies other terms.
