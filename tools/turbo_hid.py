#!/usr/bin/env python3
"""Configure turbo (auto-repeat) on a Keychron Q19 HE 8K over raw HID.

Packet formats are taken from the firmware sources:
  apps/keychron/common/keychron_raw_hid.[ch]        command groups
  apps/keychron/analog_matrix/analog_matrix.c      AMC_* commands (group 0xA9)
  apps/keychron/analog_matrix/profile.c            profile_set_adv_mode()
  apps/keychron/latching_key/latching_key.c        LATCH_TURBO_MS_GET/SET (group 0xA7)

Requires: pip install hidapi
"""

import argparse
import struct
import sys

VID, PID = 0x3434, 0x1005
USAGE_PAGE, USAGE = 0xFF60, 0x61  # apps/configs/raw_config.h
REPORT_SIZE = 32  # HID_RAW_USAGE_OUT_SIZE

KC_MISC_CMD_GROUP = 0xA7
KC_ANALOG_MATRIX = 0xA9

LATCH_TURBO_MS_GET = 0x1F
LATCH_TURBO_MS_SET = 0x20
MS_MIN, MS_MAX, MS_DEFAULT, MS_CPS = 10, 1000, 250, 0xFFFF

AMC_GET_VERSION = 0x01
AMC_GET_PROFILES_INFO = 0x10
AMC_GET_PROFILE_RAW = 0x12
AMC_SET_ADVANCE_MODE = 0x15
AMC_SAVE_PROFILE = 0x1F

ADV_MODE_CLEAR = 0
ADV_MODE_TURBO = 5

AKM_DKR, AKM_TURBO = 7, 8  # analog_matrix_type.h

ROWS, COLS = 5, 14  # q19_he_8k/ansi/config.h
KEY_CFG_SIZE = 7  # SIZE_OF_ANALOG_KEY_CONFIG_T
KEY_CFG_START = KEY_CFG_SIZE  # analog_matrix_profile_t: 7-byte global config first
RAW_CHUNK = 26  # profile_get_raw_data() rejects size > 26

FEATURES = {1 << 1: "reset-keys", 1 << 2: "dkr", 1 << 3: "turbo", 1 << 4: "disable-gamepad"}


def packet(*payload):
    buf = bytearray(REPORT_SIZE)
    buf[: len(payload)] = bytes(payload)
    return bytes(buf)


class Device:
    def __init__(self, dry_run, report_id):
        self.dry_run = dry_run
        self.report_id = report_id
        self.dev = None
        if dry_run:
            return
        try:
            import hid
        except ImportError:
            sys.exit("Missing dependency: pip install hidapi")
        path = None
        for info in hid.enumerate(VID, PID):
            if info["usage_page"] == USAGE_PAGE and info["usage"] == USAGE:
                path = info["path"]
                break
        if path is None:
            sys.exit("Q19 HE 8K raw HID interface (0x3434:0x1005, usage 0xFF60/0x61) not found")
        self.dev = hid.device()
        self.dev.open_path(path)

    def xfer(self, pkt):
        out = bytes([self.report_id]) + pkt
        print("TX", out.hex(" "))
        if self.dry_run:
            return None
        self.dev.write(out)
        rsp = bytes(self.dev.read(REPORT_SIZE, 1000))
        if len(rsp) < 3:
            sys.exit("No response from keyboard")
        print("RX", rsp.hex(" "))
        return rsp


def check(rsp, what):
    # Set commands answer with byte 2 = 0 on success, 1 on failure.
    if rsp is not None and rsp[2] != 0:
        sys.exit(f"{what} failed (keyboard returned status {rsp[2]})")


def current_profile(dev):
    rsp = dev.xfer(packet(KC_ANALOG_MATRIX, AMC_GET_PROFILES_INFO))
    return rsp[2] if rsp else 0


def ms_get(dev):
    rsp = dev.xfer(packet(KC_MISC_CMD_GROUP, LATCH_TURBO_MS_GET))
    if rsp is None:
        return None
    check(rsp, "turbo ms get")
    return struct.unpack_from("<HHHH", rsp, 3)  # stored, min, max, default


def describe_ms(stored, default):
    if stored == MS_CPS:
        return "per-key CPS"
    return f"{stored or default} ms" + (" (default)" if stored == 0 else "")


def print_ms(ms):
    print("global turbo period:", describe_ms(ms[0], ms[3]), f"(range {ms[1]}-{ms[2]} ms)")


def cmd_list(dev, args):
    rsp = dev.xfer(packet(KC_ANALOG_MATRIX, AMC_GET_VERSION))
    if rsp:
        feats = [n for bit, n in FEATURES.items() if rsp[4] & bit]
        print("analog matrix features:", ", ".join(feats) or "none")
    prof = args.profile if args.profile is not None else current_profile(dev)
    ms = ms_get(dev)
    if ms:
        print_ms(ms)
    total = KEY_CFG_START + KEY_CFG_SIZE * ROWS * COLS
    data = bytearray()
    for off in range(0, total, RAW_CHUNK):
        size = min(RAW_CHUNK, total - off)
        rsp = dev.xfer(packet(KC_ANALOG_MATRIX, AMC_GET_PROFILE_RAW, prof, off & 0xFF, off >> 8, size))
        if rsp is None:
            return
        data += rsp[6 : 6 + size]
    for r in range(ROWS):
        for c in range(COLS):
            start = KEY_CFG_START + KEY_CFG_SIZE * (r * COLS + c)
            cfg = data[start : start + KEY_CFG_SIZE]
            adv = cfg[5] >> 4  # adv_mode is the top 4 bits of byte 5
            if adv in (AKM_TURBO, AKM_DKR):
                kind = "turbo" if adv == AKM_TURBO else "dkr"
                print(f"profile {prof} key row={r} col={c}: {kind}, per-key {cfg[6]} CPS")


def set_adv(dev, args, mode, freq):
    prof = args.profile if args.profile is not None else current_profile(dev)
    check(dev.xfer(packet(KC_ANALOG_MATRIX, AMC_SET_ADVANCE_MODE, prof, mode, args.row, args.col, freq)), "set key")
    if args.save:
        check(dev.xfer(packet(KC_ANALOG_MATRIX, AMC_SAVE_PROFILE, prof)), "save profile")


def cmd_set_key(dev, args):
    if not 1 <= args.cps <= 100:
        sys.exit("--cps must be 1-100")
    set_adv(dev, args, ADV_MODE_TURBO, args.cps)


def cmd_clear_key(dev, args):
    set_adv(dev, args, ADV_MODE_CLEAR, 0)


def cmd_ms_get(dev, args):
    ms = ms_get(dev)
    if ms:
        print_ms(ms)


def cmd_ms_set(dev, args):
    v = args.value.lower()
    if v == "default":
        ms = 0
    elif v == "cps":
        ms = MS_CPS
    else:
        ms = int(v)
        if not MS_MIN <= ms <= MS_MAX:
            sys.exit(f"ms must be {MS_MIN}-{MS_MAX}, 'default' or 'cps'")
    check(dev.xfer(packet(KC_MISC_CMD_GROUP, LATCH_TURBO_MS_SET, ms & 0xFF, ms >> 8)), "set turbo ms")


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--dry-run", action="store_true", help="print packets without opening the device")
    p.add_argument("--report-id", type=lambda x: int(x, 0), default=0,
                   help="leading report ID byte for hidapi writes (default 0 = no report ID)")
    sub = p.add_subparsers(dest="cmd", required=True)

    s = sub.add_parser("list", help="show features, global period and turbo/DKR keys")
    s.add_argument("--profile", type=int)
    s.set_defaults(fn=cmd_list)

    s = sub.add_parser("set-key", help="make the key at row/col a turbo key")
    s.add_argument("row", type=int)
    s.add_argument("col", type=int)
    s.add_argument("--cps", type=int, default=4, help="per-key taps/s 1-100 (used when the global period is 'cps')")
    s.add_argument("--profile", type=int)
    s.add_argument("--save", action="store_true", help="persist the profile to EEPROM")
    s.set_defaults(fn=cmd_set_key)

    s = sub.add_parser("clear-key", help="remove advanced mode from the key at row/col")
    s.add_argument("row", type=int)
    s.add_argument("col", type=int)
    s.add_argument("--profile", type=int)
    s.add_argument("--save", action="store_true")
    s.set_defaults(fn=cmd_clear_key)

    s = sub.add_parser("ms-get", help="read the global turbo period")
    s.set_defaults(fn=cmd_ms_get)

    s = sub.add_parser("ms-set", help="set the global turbo period: 10-1000, 'default' (250) or 'cps'")
    s.add_argument("value")
    s.set_defaults(fn=cmd_ms_set)

    args = p.parse_args()
    if args.cmd in ("set-key", "clear-key") and not (0 <= args.row < ROWS and 0 <= args.col < COLS):
        sys.exit(f"row must be 0-{ROWS - 1} and col 0-{COLS - 1}")
    args.fn(Device(args.dry_run, args.report_id), args)


if __name__ == "__main__":
    main()
