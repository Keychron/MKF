# Keychron Magnetic Keyboard Firmware (MKF)

MKF is the open-source firmware for supported Keychron magnetic keyboards. This repository includes keyboard configurations, drivers, board support and build tools.

[Supported models](apps/keychron/keyboard/keymap/) | [Build guide](BUILD.md) | [Settings and recovery](BUILD.md#8-saved-settings-and-recovery) | [Contributing](CONTRIBUTING.md) | [Changelog](CHANGELOG.md)

## Get the source

Clone MKF with its [HPM_SDK](https://github.com/Keychron/HPM_SDK) submodule. Git checks out the pinned revision in the local `hpm_sdk/` directory. If the SDK checkout fails, follow the [SDK check](BUILD.md#1-get-the-source).

```sh
git clone --recurse-submodules https://github.com/Keychron/MKF.git
cd MKF
git submodule status
```

## Build and update

### Build the firmware

For your first build, [choose a toolchain](BUILD.md#2-choose-a-toolchain) and follow the setup instructions for your platform. Run the commands below from the repository root. Replace `keychron/q6_he_8k/ansi` (Keychron Q6 HE 8K, US ANSI) with the exact ID for your model and layout from `list-keyboards`.

**[Windows PowerShell 5.1 or PowerShell 7](BUILD.md#4-native-windows-powershell)**

```powershell
.\mkf list-keyboards
.\mkf compile -kb keychron/q6_he_8k/ansi
```

**[Linux, WSL and macOS](BUILD.md#3-linux-wsl-and-macos)**

```sh
./mkf list-keyboards
./mkf compile -kb keychron/q6_he_8k/ansi
```

### Verify the build

[Check the selected configuration and output file](BUILD.md#6-verify-the-build). For the Q6 HE 8K example, the final `Firmware` line points to `build/output/keychron_q6_he_8k_ansi_1060_v1.1.0.bin`.

### Flash the firmware

**Firmware updates may erase saved settings, including calibration.** Before entering BOOT mode, [export or record any custom settings you want to keep](BUILD.md#before-flashing).

1. Before entering BOOT mode, [compare the USB PID](BUILD.md#check-the-usb-pid) in the filename (`1060` above) with the PID reported by the original Keychron firmware. Recheck the build ID if they differ unexpectedly.
2. [Enter BOOT mode](BUILD.md#enter-boot-mode). **Esc** erases all saved settings immediately. The **physical button under the spacebar** preserves them on entry, but the new firmware may still [reset them at startup](BUILD.md#settings-retention).
3. Open [Keychron MKF updater](https://launcher.keychron.com/mkf-updater/) and flash the verified `.bin` file.

## Customize your keyboard

Find your model in the [keyboard directory](apps/keychron/keyboard/keymap/) and choose the layout that matches your keyboard. For example, the [Q6 HE 8K](apps/keychron/keyboard/keymap/q6_he_8k/readme.md#edit-the-keymap) uses the following files for US ANSI.

| File | What to edit |
| --- | --- |
| [ansi/keymap.c](apps/keychron/keyboard/keymap/q6_he_8k/ansi/keymap.c) | Key assignments and behavior specific to this layout |
| [ansi/config.h](apps/keychron/keyboard/keymap/q6_he_8k/ansi/config.h) | Hardware settings, USB identifiers and matrix mapping |
| [keyboard.c](apps/keychron/keyboard/keymap/q6_he_8k/keyboard.c) | Encoder settings and behavior shared across layouts |
| [keyboard.h](apps/keychron/keyboard/keymap/q6_he_8k/keyboard.h) | Declarations shared across layouts |

**Changing default keys?** The keyboard uses its saved keymap even if you never edited it in Launcher. Swapping two keys in `keymap.c` leaves the layout CRC32 unchanged. See [how to apply new defaults](BUILD.md#testing-changes-to-keymapc) before flashing.

For custom behavior, define each [hook](apps/keychron/keyboard/user_hooks.h) once per build, in either `keymap.c` or `keyboard.c`. For example, this hook ignores Caps Lock presses and releases while letting other keys through.

```c
bool process_record_user(uint16_t keycode, keyrecord_t *record)
{
    (void)record;
    return keycode != KC_CAPS_LOCK;
}
```

Keep callbacks nonblocking. Rebuild with the same keyboard ID after editing.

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

Save any local changes first. On a tracking branch, run `git pull --ff-only`, then `git submodule update --init --recursive`. See [troubleshooting](BUILD.md#9-troubleshooting) if the SDK changes.

## Configure turbo from a script

[`tools/turbo_hid.py`](tools/turbo_hid.py) talks to a Keychron Q19 HE 8K (VID `0x3434`, PID `0x1005`) over raw HID. Install the dependency with `pip install hidapi`.

```
python tools/turbo_hid.py list                        # features, global period, turbo/DKR keys
python tools/turbo_hid.py ms-set 250                  # 10-1000 ms, 'default' (250) or 'cps' (per-key CPS)
python tools/turbo_hid.py set-key 2 3 --save          # row 2, col 3 becomes a turbo key
python tools/turbo_hid.py clear-key 2 3 --save
python tools/turbo_hid.py --dry-run set-key 2 3       # print the packets, send nothing
```

`row` and `col` are matrix positions (5 rows, 14 columns), not keycodes: a turbo key repeats whatever the key already types. `--cps` sets the per-key rate that applies only when the global period is `cps`. The script uses the active profile unless `--profile` is given. Packet formats come from the firmware (`profile.c`, `analog_matrix.c`, `latching_key.c`). Pass `--report-id` if your hidapi setup needs a report ID byte other than 0.

The Q19 HE 8K always boots on HE profile 0 (turbo keys are stored per profile). Fn+P then Z/X/C still switches profiles while running, but the next power cycle returns to profile 0.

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
