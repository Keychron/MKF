# Contributing to Keychron MKF

## Report a bug

Search [existing issues](https://github.com/Keychron/MKF/issues) first. If you open a new issue, include the following details where relevant.

- Keyboard model, hardware revision, and firmware version or commit.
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
- For firmware changes, follow the [build guide](BUILD.md) and [verify the output](BUILD.md#verify-the-build) for the affected keyboard IDs. If you have the hardware, repeat the steps that exposed the bug.
- For documentation changes, check the links and commands you edited. Maintainers update the [changelog](CHANGELOG.md) for releases.

## Submit a pull request

Review your changes with `git status`. Stage the intended files with `git add`, then adapt the example message and branch name below.

```sh
git diff --cached --check
git diff --cached --stat
git commit -m "Fix the keyboard layout selection"
git push -u origin fix/keyboard-layout
```

Open a [pull request](https://github.com/Keychron/MKF/compare) from your fork's branch into `Keychron/MKF:main`. Explain the problem and your change, and link any related issue. For firmware changes, list the models you built and report hardware tests separately. Mention any checks you could not run.
