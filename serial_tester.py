#!/usr/bin/env python3
"""
Host-side UART tester for Arduino Uno parser.

Usage:
  python3 serial_tester.py --port /dev/cu.usbmodem1101
  python3 serial_tester.py --port COM3 --interactive

Requires: pip install pyserial
"""
from __future__ import annotations

import argparse
import sys
import time

try:
    import serial
except ImportError:
    print("Install pyserial: pip install pyserial", file=sys.stderr)
    sys.exit(1)

BAUD = 115200
FRAME_END = b"\r\n"


def send_frame(ser: serial.Serial, body: str) -> None:
    ser.write(f"${body}".encode("ascii") + FRAME_END)
    ser.flush()


def read_lines(ser: serial.Serial, timeout_s: float = 1.0) -> list[str]:
    deadline = time.time() + timeout_s
    lines: list[str] = []
    while time.time() < deadline:
        raw = ser.readline()
        if not raw:
            continue
        lines.append(raw.decode("ascii", errors="replace").strip())
    return lines


def run_tests(ser: serial.Serial) -> int:
    tests = [
        ("PING", "$PONG"),
        ("VER", "$OK,1.0.0"),
        ("LED,ON", "$OK,LED ON"),
        ("LED,OFF", "$OK,LED OFF"),
        ("ECHO,Hello", "$OK,Hello"),
        ("UNKNOWN", "$ERR,unknown command"),
    ]

    failed = 0
    for body, expect_prefix in tests:
        send_frame(ser, body)
        lines = read_lines(ser, 0.5)
        joined = " | ".join(lines)
        ok = any(line.startswith(expect_prefix) for line in lines)
        status = "PASS" if ok else "FAIL"
        print(f"[{status}] ${body} -> {joined}")
        if not ok:
            failed += 1
        time.sleep(0.1)

    return failed


def interactive(ser: serial.Serial) -> None:
    print("Interactive mode. Type command body without $ (e.g. PING or LED,ON). Ctrl+C to quit.")
    while True:
        try:
            body = input("> ").strip()
        except (EOFError, KeyboardInterrupt):
            print()
            break
        if not body:
            continue
        send_frame(ser, body)
        for line in read_lines(ser, 0.5):
            print(f"< {line}")


def main() -> int:
    ap = argparse.ArgumentParser(description="Arduino UART parser host tester")
    ap.add_argument("--port", "-p", required=True, help="Serial port (e.g. /dev/cu.usbmodem1101)")
    ap.add_argument("--interactive", "-i", action="store_true", help="Interactive shell")
    args = ap.parse_args()

    with serial.Serial(args.port, BAUD, timeout=0.2) as ser:
        time.sleep(2.0)  # allow Arduino reset after port open
        ser.reset_input_buffer()
        print(f"Connected to {args.port} @ {BAUD}")
        boot = read_lines(ser, 1.5)
        if boot:
            print("Boot messages:", " | ".join(boot))

        if args.interactive:
            interactive(ser)
            return 0

        failed = run_tests(ser)
        print(f"\n{len(['PING','VER','LED,ON','LED,OFF','ECHO,Hello','UNKNOWN']) - failed} passed, {failed} failed")
        return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
