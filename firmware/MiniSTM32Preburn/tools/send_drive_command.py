#!/usr/bin/env python3
"""Send a direct low-speed drive command to MiniSTM32Preburn."""

from __future__ import annotations

import argparse
import struct
import time

import serial


FRAME_LEN = 22
SOF = b"\xAA\x55"
VER = 0x01
TYPE_CMD_FOLLOW = 0x10

GEAR_REVERSE = 1
GEAR_NEUTRAL = 2
GEAR_DRIVE = 3


def crc16_modbus(data: bytes) -> int:
    crc = 0xFFFF
    for b in data:
        crc ^= b
        for _ in range(8):
            if crc & 1:
                crc = (crc >> 1) ^ 0xA001
            else:
                crc >>= 1
    return crc & 0xFFFF


def build_frame(seq: int, throttle: int, gear: int, brake: bool) -> bytes:
    buf = bytearray(FRAME_LEN)
    buf[0:2] = SOF
    buf[2] = VER
    buf[3] = TYPE_CMD_FOLLOW
    struct.pack_into("<H", buf, 4, seq & 0xFFFF)
    struct.pack_into("<I", buf, 6, int(time.time() * 1000) & 0xFFFFFFFF)
    struct.pack_into("<H", buf, 10, 0)
    struct.pack_into("<h", buf, 12, 0)
    struct.pack_into("<H", buf, 14, max(0, min(1000, throttle)))
    buf[16] = 1 if brake else 0
    buf[17] = gear
    buf[18] = 0
    buf[19] = 0
    struct.pack_into("<H", buf, 20, crc16_modbus(bytes(buf[2:20])))
    return bytes(buf)


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--port", default="COM3")
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument("--throttle", type=int, default=80, help="0..1000, firmware caps at 200 by default")
    parser.add_argument("--duration", type=float, default=0.5)
    parser.add_argument("--reverse", action="store_true")
    parser.add_argument("--brake", action="store_true")
    args = parser.parse_args()

    gear = GEAR_REVERSE if args.reverse else GEAR_DRIVE
    if args.brake or args.throttle <= 0:
        gear = GEAR_NEUTRAL

    deadline = time.time() + max(0.05, args.duration)
    seq = 0
    with serial.Serial(args.port, args.baud, timeout=0.05) as ser:
        while time.time() < deadline:
            ser.write(build_frame(seq, args.throttle, gear, args.brake))
            ser.flush()
            seq += 1
            time.sleep(0.05)
        ser.write(build_frame(seq, 0, GEAR_NEUTRAL, True))
        ser.flush()

    print("Sent stop command after drive burst.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
