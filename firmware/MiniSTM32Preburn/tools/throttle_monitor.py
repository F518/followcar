#!/usr/bin/env python3
"""Read ASCII throttle reports from MiniSTM32Preburn v0.3.0."""

from __future__ import annotations

import argparse
import time

import serial


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--port", default="COM3")
    parser.add_argument("--baud", type=int, default=115200)
    args = parser.parse_args()

    with serial.Serial(args.port, args.baud, timeout=0.5) as ser:
        ser.reset_input_buffer()
        print(f"Listening on {args.port} at {args.baud}. Press Ctrl+C to stop.")
        try:
            while True:
                line = ser.readline().decode("ascii", errors="replace").strip()
                if line:
                    print(time.strftime("%H:%M:%S"), line)
        except KeyboardInterrupt:
            print()

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
