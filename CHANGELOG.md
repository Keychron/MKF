# Changelog

## [Unreleased]

**Before entering BOOT mode, [export or record any custom settings you want to keep](BUILD.md#before-flashing).** On first startup, MKF clears all saved settings, including calibration, if the previous firmware did not store an EEPROM layout CRC32 or the stored CRC32 differs. This applies even if you entered BOOT mode with the physical button under the spacebar. See [saved settings and recovery](BUILD.md#8-saved-settings-and-recovery).

### Added

- Added a global turbo tap period in milliseconds that defaults to 250 ms (4 taps per second), so turbo keys repeat at that rate without any setup. The new raw HID commands `LATCH_TURBO_MS_GET` (0x1F) and `LATCH_TURBO_MS_SET` (0x20) read and write it as a 16-bit little-endian value: 10 to 1000 ms, 0 to restore the 250 ms default, or 0xFFFF to make each key use its own taps-per-second value as before. It is saved in the previously unused header field of the latching-key EEPROM area, so saved settings and HID record formats are unchanged. The period also applies to analog-matrix turbo keys (not DKR). Existing turbo keys switch from their taps-per-second value to 250 ms after updating; send 0xFFFF to keep the old behavior.
- Added a size check for `flash_xip` builds. CMake reports the space remaining before EEPROM and removes empty or oversized firmware images.
- Added a README for each keyboard model with layout IDs, USB PIDs, build commands and flashing instructions.
- Added hooks for key events, initialization, layer changes, periodic tasks and EEPROM resets.
- Documented how each method of entering BOOT mode affects saved settings.

### Changed

- The Q19 HE 8K now always starts on HE profile 0 after power-up (`PROFILE_BOOT_PROFILE_0` in its `config.h`). Switching profiles at runtime with Fn+P then Z/X/C still works and is saved as before, but the saved choice is not used at the next boot. No EEPROM or HID layout changes.

- Replaced the VIA build date check with an EEPROM layout CRC32. Changing the build date or default key assignments alone leaves the saved keymap in effect. See [testing changes to `keymap.c`](BUILD.md#testing-changes-to-keymapc).
- Aligned Windows and Unix build checks for keyboard IDs, CMake versions, the pinned SDK revision and the generated `.bin` file.
- Moved layout settings and key assignments into separate `config.h` and `keymap.c` files. Shared model code lives in `keyboard.c` and `keyboard.h`.
- Updated keyboard IDs to include the layout or variant. For example, `keychron/q6_he_8k_us` is now `keychron/q6_he_8k/ansi`. Use the [list command for your platform](README.md#build-and-update) to find your new ID.
- Included the keyboard ID, USB PID and firmware version in firmware filenames.
- Simplified PowerShell commands to use `.\mkf`.
- Stopped generating SEGGER Embedded Studio projects during CMake configuration.
- Documented the fork and pull request workflow and removed the repository hooks that required scoped commit titles and changelog edits.

### Fixed

- Fixed the patch number in the firmware version reported by the factory test command.
- Fixed analog-matrix turbo and DKR keys being limited to 5 taps per second or more. A saved frequency of 1 to 4 was reset to 100, turbo clamped to 5 and the HID command rejected values below 5. Frequencies from 1 to 100 are now honored, so turbo can go down to 1 tap per second.
- Preserved calibration mask bits for columns beyond the first 16.
- Corrected the Q16 HE 8K US LED count from 67 to 68 while keeping the EEPROM offsets for the first 67 LEDs.
- Fixed overlapping memory copies when updating RGB key hit history.

## Initial release

- Include the Keychron magnetic keyboard application, model configurations, drivers and board support.
- Build with `mkf` on Linux, WSL and macOS or `mkf.ps1` on Windows.
- Use the pinned [Keychron SDK](https://github.com/Keychron/HPM_SDK) for all builds.
- Document model selection, build verification and firmware updates with Keychron MKF updater.
