#!/usr/bin/env python3
"""PC-side protocol smoke test for MiniSTM32Preburn."""

from __future__ import annotations

import argparse
import struct
import time

import serial


FRAME_LEN = 22
SOF = b"\xAA\x55"
VER = 0x01
TYPE_CMD_FOLLOW = 0x10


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


def build_frame(frame_type: int, seq: int, steer_01deg: int, throttle_ref: int, brake: int) -> bytes:
    now_ms = int(time.time() * 1000) & 0xFFFFFFFF
    buf = bytearray(FRAME_LEN)
    buf[0:2] = SOF
    buf[2] = VER
    buf[3] = frame_type
    struct.pack_into("<H", buf, 4, seq & 0xFFFF)
    struct.pack_into("<I", buf, 6, now_ms)
    struct.pack_into("<H", buf, 10, 0)
    struct.pack_into("<h", buf, 12, int(steer_01deg))
    struct.pack_into("<H", buf, 14, max(0, min(1000, int(throttle_ref))))
    buf[16] = 1 if brake else 0
    buf[17] = 3
    buf[18] = 0
    buf[19] = 0
    struct.pack_into("<H", buf, 20, crc16_modbus(bytes(buf[2:20])))
    return bytes(buf)


def parse_frame(buf: bytes) -> dict | None:
    if len(buf) != FRAME_LEN or buf[:2] != SOF:
        return None
    if crc16_modbus(buf[2:20]) != struct.unpack_from("<H", buf, 20)[0]:
        return None
    return {
        "type": buf[3],
        "seq": struct.unpack_from("<H", buf, 4)[0],
        "ts_ms": struct.unpack_from("<I", buf, 6)[0],
        "speed_01kmh": struct.unpack_from("<H", buf, 10)[0],
        "steer_01deg": struct.unpack_from("<h", buf, 12)[0],
        "throttle_ref": struct.unpack_from("<H", buf, 14)[0],
        "brake": buf[16],
        "gear": buf[17],
        "flags": buf[18],
    }


def read_one_frame(ser: serial.Serial, deadline: float) -> dict | None:
    buf = bytearray()
    while time.time() < deadline:
        b = ser.read(1)
        if not b:
            continue
        if len(buf) == 0 and b != SOF[:1]:
            continue
        if len(buf) == 1 and b != SOF[1:2]:
            buf.clear()
            if b == SOF[:1]:
                buf.extend(b)
            continue
        buf.extend(b)
        if len(buf) == FRAME_LEN:
            parsed = parse_frame(bytes(buf))
            buf.clear()
            if parsed:
                return parsed
    return None


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--port", default="COM3")
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument("--timeout", type=float, default=5.0)
    args = parser.parse_args()

    with serial.Serial(args.port, args.baud, timeout=0.05) as ser:
        ser.reset_input_buffer()
        print(f"Listening on {args.port} at {args.baud}...")
        first = read_one_frame(ser, time.time() + args.timeout)
        if not first:
            print("No valid MCU frame received.")
            return 1
        print("RX:", first)

        cmd = build_frame(TYPE_CMD_FOLLOW, 1, steer_01deg=120, throttle_ref=250, brake=0)
        ser.write(cmd)
        ser.flush()
        print("TX: TYPE=0x10 steer=12.0deg throttle=250 brake=0")

        second = read_one_frame(ser, time.time() + args.timeout)
        if not second:
            print("No valid MCU frame received after command.")
            return 1
        print("RX:", second)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
