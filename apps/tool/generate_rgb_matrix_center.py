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

import argparse
from pathlib import Path
import re
from typing import List, Tuple


KEYBOARD_INCLUDES = re.compile(
    r"^[ \t]*#[ \t]*(?:if|elif)[ \t]+defined[ \t]*\([ \t]*([A-Z][A-Z0-9_]*)[ \t]*\)"
    r"[ \t]*\r?\n[ \t]*#[ \t]*include[ \t]+\"([^\"]+)\"",
    flags=re.MULTILINE,
)


def list_keyboards(config: Path) -> List[str]:
    config_text = config.read_text(encoding="utf-8", errors="ignore")
    return sorted(
        "keychron/" + Path(header).parent.as_posix()
        for _, header in KEYBOARD_INCLUDES.findall(config_text)
        if (config.parent / header).is_file()
    )


def select_keyboard(config: Path, project: str) -> Tuple[str, Path]:
    config_text = config.read_text(encoding="utf-8", errors="ignore")
    if not project:
        selection_match = re.search(
            r"Project Selection.*?(?=Include the selected project configuration)",
            config_text,
            flags=re.DOTALL,
        )
        if not selection_match:
            raise RuntimeError(f"Cannot find project selection section in {config}")

        enabled_projects = re.findall(
            r"^[ \t]*#define[ \t]+([A-Z][A-Z0-9_]*)\b",
            selection_match.group(0),
            flags=re.MULTILINE,
        )
        if len(enabled_projects) != 1:
            raise RuntimeError(
                f"Expected one enabled keyboard project in {config}, found: {enabled_projects}"
            )
        project = enabled_projects[0]

    header = dict(KEYBOARD_INCLUDES.findall(config_text)).get(project)
    if header is None:
        raise RuntimeError(f"Unknown keyboard {project!r}. See the model macros in {config.name}.")

    keyboard_header = config.parent / header
    if not keyboard_header.is_file():
        raise RuntimeError(f"Keyboard {project!r} requires the missing header {keyboard_header.name}.")
    return project, keyboard_header


def firmware_name(project: str, header: Path, text: str) -> str:
    def hex_word(macro: str) -> str:
        values = re.findall(
            rf"^[ \t]*#define[ \t]+{macro}[ \t]+0[xX]([0-9a-fA-F]{{4}})[ \t]*(?://|/\*|$)",
            text, re.MULTILINE,
        )
        if len(values) != 1:
            raise RuntimeError(f"Expected one four-digit hex definition of {macro} in {header}")
        return values[0]

    pid = hex_word("KB_PRODUCT_ID")
    version = hex_word("KB_DEVICE_VER").lower()
    major = version[:2].lstrip("0") or "0"
    return f"{project.lower()}_{pid.upper()}_v{major}.{version[2]}.{version[3]}"


def generate_rgb_matrix_center(keyboard_header: Path, keyboard_text: str, output: Path) -> None:
    positions_match = re.search(
        r"^[ \t]*#define[ \t]+KB_LED_POSITIONS\b(.*?)"
        r"(?=^[ \t]*#define[ \t]+KB_LED_FLAGS\b)",
        keyboard_text,
        flags=re.MULTILINE | re.DOTALL,
    )
    if not positions_match:
        raise RuntimeError(f"Cannot find KB_LED_POSITIONS in {keyboard_header}")

    positions = [
        (int(x), int(y))
        for x, y in re.findall(
            r"\{[ \t]*(\d+)[ \t]*,[ \t]*(\d+)[ \t]*\}",
            positions_match.group(1),
        )
    ]
    if not positions:
        raise RuntimeError(f"KB_LED_POSITIONS contains no coordinates in {keyboard_header}")

    min_x = min(x for x, _ in positions)
    max_x = max(x for x, _ in positions)
    min_y = min(y for _, y in positions)
    max_y = max(y for _, y in positions)

    content = (
        "/* Generated from KB_LED_POSITIONS; do not edit. */\n"
        "#pragma once\n\n"
        f"#define RGB_MATRIX_COORDINATE_MIN_X {min_x}\n"
        f"#define RGB_MATRIX_COORDINATE_MAX_X {max_x}\n"
        f"#define RGB_MATRIX_COORDINATE_MIN_Y {min_y}\n"
        f"#define RGB_MATRIX_COORDINATE_MAX_Y {max_y}\n"
    )
    data = content.encode("utf-8")
    output.parent.mkdir(parents=True, exist_ok=True)
    if not output.exists() or output.read_bytes() != data:
        output.write_bytes(data)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="List keyboard models or generate RGB matrix coordinate bounds.")
    parser.add_argument("config", type=Path)
    parser.add_argument("output", type=Path, nargs="?")
    parser.add_argument("--keyboard", default="", help="Keyboard project macro selected by CMake.")
    parser.add_argument("--list-keyboards", action="store_true", help="List models with configuration headers.")
    parser.add_argument("--app-name-file", type=Path, help="Write the SDK output basename for this model.")
    args = parser.parse_args()
    try:
        if args.list_keyboards:
            for keyboard in list_keyboards(args.config):
                print(keyboard)
        elif args.output is None:
            parser.error("an output path is required when generating RGB matrix bounds")
        else:
            project, header = select_keyboard(args.config, args.keyboard)
            text = header.read_text(encoding="utf-8", errors="ignore")
            generate_rgb_matrix_center(header, text, args.output)
            if args.app_name_file:
                name = firmware_name(project, header, text)
                args.app_name_file.write_bytes((name + "\n").encode("ascii"))
            print(header.as_posix())
    except (OSError, RuntimeError) as error:
        parser.error(str(error))
