#Requires -Version 5.1
# Copyright 2025 @ Keychron (https://www.keychron.com)
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 2 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program. If not, see <http://www.gnu.org/licenses/>.

param([string]$Command, [string]$kb, [switch]$c)

$ErrorActionPreference = 'Stop'
$PSNativeCommandUseErrorActionPreference = $false
$usage = @'
Usage:
  .\mkf list-keyboards
  .\mkf compile [-c] -kb keychron/q6_he_8k/ansi

  -c  Clean build outputs before compiling.
  Set GNURISCV_TOOLCHAIN_PATH to the xPack directory containing bin.
'@

function Invoke-Checked {
    param($Program, [string[]]$Arguments)
    & $Program @Arguments
    if ($LASTEXITCODE -ne 0) { throw "$Program failed (exit $LASTEXITCODE). See the output above." }
}

function Get-KeyboardToolchain($CachedPath) {
    $root = $env:GNURISCV_TOOLCHAIN_PATH
    if (!$root -and $CachedPath -and (Test-Path -LiteralPath "$CachedPath/bin/riscv-none-elf-gcc.exe")) {
        $root = $CachedPath
    }
    if (!$root) {
        $gcc = Get-Command riscv-none-elf-gcc.exe -CommandType Application -ErrorAction SilentlyContinue
        if ($gcc) { $root = Split-Path (Split-Path $gcc.Source) }
    }
    if (!$root) { throw 'Set GNURISCV_TOOLCHAIN_PATH to the xPack root containing bin. See BUILD.md section 4.' }
    foreach ($tool in 'gcc','g++','ar','ranlib','objcopy','objdump') {
        if (!(Test-Path -LiteralPath "$root/bin/riscv-none-elf-$tool.exe" -PathType Leaf)) {
            throw "Missing riscv-none-elf-$tool.exe in $root/bin. Check GNURISCV_TOOLCHAIN_PATH."
        }
    }
    return (Resolve-Path -LiteralPath $root).Path.Replace('\','/')
}

function Test-KeyboardSdk {
    if (!(Test-Path -LiteralPath 'hpm_sdk/.git')) { throw 'Missing hpm_sdk submodule. See BUILD.md section 1.' }
    $pin = Invoke-Checked git @('rev-parse','HEAD:hpm_sdk')
    $current = Invoke-Checked git @('-C','hpm_sdk','rev-parse','HEAD')
    if ($pin -ne $current) { throw 'hpm_sdk differs from the pinned revision. See BUILD.md section 1.' }
}

function Invoke-KeyboardBuild {
    $root = $PSScriptRoot.Replace('\','/')
    $app = "$root/apps"
    $build = "$root/build"
    $python = "$root/.venv/Scripts/python.exe"
    $ninja = "$root/.venv/Scripts/ninja.exe"
    $listArgs = @("$app/tool/generate_rgb_matrix_center.py",
        "$app/keychron/keyboard/keymap/keychron_config.h",'--list-keyboards')
    $launcher = 'python.exe'
    $prefix = @()
    if (Get-Command py.exe -ErrorAction SilentlyContinue) {
        $launcher = 'py.exe'
        $prefix = @('-3')
    }
    if (Test-Path -LiteralPath $python) {
        $models = Invoke-Checked $python $listArgs
    } else {
        $models = Invoke-Checked $launcher ($prefix + $listArgs)
    }
    if ($Command -eq 'list-keyboards') { return $models }
    if ($models -cnotcontains $kb) { throw "Unknown keyboard '$kb'. Run .\mkf list-keyboards." }

    $cache = @{}
    $cacheFile = "$build/CMakeCache.txt"
    if (Test-Path -LiteralPath $cacheFile) {
        foreach ($line in Get-Content -LiteralPath $cacheFile -Encoding UTF8) {
            if ($line -match '^(\w+):\w+=(.*)$') { $cache[$Matches[1]] = $Matches[2] }
        }
    }
    $toolchain = Get-KeyboardToolchain $cache.GNURISCV_TOOLCHAIN_PATH
    $version = @(Invoke-Checked cmake @('--version'))
    if ($version[0] -notmatch 'version (\d+\.\d+)' -or [version]$Matches[1] -lt [version]'3.24') {
        throw 'Install CMake 3.24 or later.'
    }
    Test-KeyboardSdk
    if (!(Test-Path -LiteralPath $python)) {
        Invoke-Checked $launcher ($prefix + @('-m','venv','.venv'))
    }
    & $python -c "import importlib.util as u, sys; sys.exit(u.find_spec('yaml') is None)"
    if ($LASTEXITCODE -or !(Test-Path -LiteralPath $ninja)) {
        Invoke-Checked $python @('-m','pip','install','ninja','-r','hpm_sdk/scripts/requirements.txt')
    }
    Invoke-Checked $python @('-c','import yaml')
    Invoke-Checked $ninja @('--version')

    # Bind paths explicitly so configuration also works in a new PowerShell session.
    $settings = @{
        BOARD = 'keychron_keyboard'
        CMAKE_HOME_DIRECTORY = $app
        CMAKE_CACHEFILE_DIR = $build
        CMAKE_PROJECT_NAME = 'keychron_mkf'
        CMAKE_GENERATOR = 'Ninja'
        CMAKE_MAKE_PROGRAM = $ninja
        python_exec = $python
        HPM_SDK_BASE = "$root/hpm_sdk"
        GNURISCV_TOOLCHAIN_PATH = $toolchain
        CUSTOM_TARGET_TRIPLET = 'riscv-none-elf'
    }
    $configure = @('-S',$app,'-B',$build,'-G','Ninja',
        "-Dpython_exec:FILEPATH=$python", "-DCMAKE_MAKE_PROGRAM:FILEPATH=$ninja",
        "-DHPM_SDK_BASE:PATH=$root/hpm_sdk", "-DGNURISCV_TOOLCHAIN_PATH:PATH=$toolchain",
        '-DCMAKE_POLICY_VERSION_MINIMUM=3.5','-DCUSTOM_TARGET_TRIPLET=riscv-none-elf',
        "-DBOARD=$($settings.BOARD)",'-DCMAKE_BUILD_TYPE=flash_xip','-DRV_ARCH=rv32imac_zicsr_zifencei',
        "-DKEYBOARD=$kb",'-DANALOG_TRAVEL_VARIANT=auto')
    foreach ($key in $settings.Keys) {
        if ($cache.Count -and ($cache[$key] -ne $settings[$key] -or $cache.HPM_SDK_TOOLCHAIN_VARIANT)) {
            Write-Host 'Refreshing incomplete or changed CMake configuration.'
            $configure += '--fresh'
            break
        }
    }
    Write-Host "Keyboard: $kb"
    Write-Host "Compiler: $toolchain/bin/riscv-none-elf-gcc.exe"
    Invoke-Checked cmake $configure
    $buildArgs = @('--build',$build,'--parallel')
    if ($c) { $buildArgs += '--clean-first' }
    Invoke-Checked cmake $buildArgs
    $appName = Get-Content -LiteralPath "$build/generated/app-name.txt" -Encoding ASCII
    $image = Get-Item -LiteralPath "$build/output/$appName.bin" -ErrorAction Stop
    if ($image.PSIsContainer -or !$image.Length) { throw "Invalid firmware image: $($image.FullName)" }
    Write-Host "Firmware: $($image.FullName) ($($image.Length) bytes)"
}

if ($Command -in 'help','--help','-h') { Write-Output $usage; exit 0 }
if ($args.Count -or !(($Command -eq 'list-keyboards' -and !$kb -and !$c) -or
    ($Command -eq 'compile' -and $kb))) { Write-Output $usage; exit 2 }

$oldVariant = $env:HPM_SDK_TOOLCHAIN_VARIANT
Push-Location -LiteralPath $PSScriptRoot
try {
    $env:HPM_SDK_TOOLCHAIN_VARIANT = $null
    Invoke-KeyboardBuild
} catch {
    [Console]::Error.WriteLine($_.Exception.Message)
    exit 1
} finally {
    $env:HPM_SDK_TOOLCHAIN_VARIANT = $oldVariant
    Pop-Location
}
