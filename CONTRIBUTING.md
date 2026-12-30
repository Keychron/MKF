# Contributing to Keychron MKF

## Report a bug

Search [existing issues](https://github.com/Keychron/MKF/issues) first. If you open a new issue, include the following details where relevant.

- Keyboard model, layout, firmware version or commit, and hardware revision if known.
- Steps to reproduce, expected behavior and what happened instead.
- For build failures, include your operating system, compiler version, exact command and first error message.

## Set up a development branch

[Fork MKF](https://github.com/Keychron/MKF/fork) and replace `YOUR-USERNAME` with your GitHub username. Run these commands in PowerShell or a POSIX shell.

```sh
git clone --recurse-submodules https://github.com/YOUR-USERNAME/MKF.git
cd MKF
git remote add upstream https://github.com/Keychron/MKF.git
```

For each change, start from the latest official `main`. Use a new branch name each time. Save any local edits before switching branches.

```sh
git fetch upstream
git switch --no-track -c fix/keyboard-layout upstream/main
git submodule update --init --recursive
```

## Make and test your changes

- Keep each pull request focused. Follow the surrounding code and the project's [.clang-format](.clang-format). Avoid reformatting unrelated files.
- Keep `hpm_sdk` at the pinned revision unless the change specifically updates the SDK. Leave generated files and firmware binaries out of the commit.
- For firmware changes, follow the [build guide](BUILD.md) and [verify the output](BUILD.md#6-verify-the-build) for the affected keyboard IDs. For shared code, include models or layouts that exercise different code paths. If you have the hardware, repeat the steps that exposed the bug.
- For documentation changes, check the links and commands you edited. Maintainers update the [changelog](CHANGELOG.md) for releases.

### Keyboard models and layouts

- Follow the [Q6 HE 8K directory structure](apps/keychron/keyboard/keymap/q6_he_8k/). Keep shared code in `keyboard.c` and `keyboard.h` and give each layout or variant its own `config.h` and `keymap.c`.
- Register each new variant in [keychron_config.h](apps/keychron/keyboard/keymap/keychron_config.h). Check that `list-keyboards` shows the expected ID and that the model's `readme.md` lists the correct ID, USB PID, matrix dimensions and build commands.
- When changing default assignments, [test the new keymap](BUILD.md#testing-changes-to-keymapc) on hardware if available. Saved assignments can mask your changes until you reset the keyboard.

### EEPROM compatibility

If you change how settings are stored, review [`layout_crc32()`](apps/services/eeconfig/eeconfig.c). A field can change meaning without changing its size or offset. Check whether existing data remains compatible and whether the CRC32 covers the change. Describe any effect on [saved settings and calibration](BUILD.md#8-saved-settings-and-recovery) in the pull request.

## Submit a pull request

Review your changes with `git status`. Stage the intended files with `git add`, then adapt the example message and branch name below.

```sh
git diff --cached --check
git diff --cached --stat
git commit -m "Fix the keyboard layout selection"
git push -u origin fix/keyboard-layout
```

Open a [pull request](https://github.com/Keychron/MKF/compare) from your fork's branch into `Keychron/MKF:main`. Explain the problem and your change, and link any related issue. For firmware changes, list the models you built and report hardware tests separately. Mention any checks you could not run.
