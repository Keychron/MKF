# Changelog

## [Unreleased]

### Added

- Added a README for each keyboard model with layout IDs, USB PIDs, build commands and flashing instructions.
- Added hooks for key events, initialization, layer changes, periodic tasks and EEPROM resets.
- Documented how each method of entering BOOT mode affects saved settings.

### Changed

- Moved layout settings and key assignments into separate `config.h` and `keymap.c` files. Shared model code lives in `keyboard.c` and `keyboard.h`.
- Updated keyboard IDs to include the layout or variant. For example, `keychron/q6_he_8k_us` is now `keychron/q6_he_8k/ansi`. Use the [list command for your platform](README.md#build-and-update) to find your new ID.
- Included the keyboard ID, USB PID and firmware version in firmware filenames.
- Simplified PowerShell commands to use `.\mkf`.
- Stopped generating SEGGER Embedded Studio projects during CMake configuration.
- Documented the fork and pull request workflow and removed the repository hooks that required scoped commit titles and changelog edits.

### Fixed

- Preserved calibration mask bits for columns beyond the first 16.
- Corrected the Q16 HE 8K US LED count from 67 to 68 while preserving the EEPROM layout for existing settings.
- Fixed overlapping memory copies when updating RGB key hit history.

## Initial release

- Include the Keychron magnetic keyboard application, model configurations, drivers and board support.
- Build with `mkf` on Linux, WSL and macOS or `mkf.ps1` on Windows.
- Use the pinned [Keychron SDK](https://github.com/Keychron/HPM_SDK) for all builds.
- Document model selection, build verification and firmware updates with Keychron MKF updater.
