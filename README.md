# Arduino Uno UART Parser

A beginner-friendly **UART command parser** for the **Arduino Uno**. Send text frames over USB serial (or hardware UART pins), and the board parses them with a **state machine**, runs commands, and replies with structured responses.

Perfect for freshers learning: serial communication, finite state machines, embedded C++, and host ↔ device protocols.

## Quick start

1. Open `firmware/arduino_uart_parser/arduino_uart_parser.ino` in **Arduino IDE**
2. Board: **Arduino Uno**, Port: your USB port, Baud: **115200**
3. Upload, open **Serial Monitor** (115200 baud, line ending **Newline** or **Both NL & CR**)
4. Send: `$PING` → expect `$PONG`

## Protocol (one line)

```
$COMMAND[,argument]\r\n
```

| Send | Response |
|------|----------|
| `$PING` | `$PONG` |
| `$VER` | `$OK,1.0.0` |
| `$LED,ON` | `$OK,LED ON` (built-in LED on pin 13) |
| `$LED,OFF` | `$OK,LED OFF` |
| `$ECHO,Hello` | `$OK,Hello` |
| `$HELP` | lists commands |
| `$BAD` | `$ERR,unknown command` |

## Project layout

```
arduino_uart_parser/
├── README.md                    ← you are here
├── docs/
│   ├── DESIGN.md                ← architecture & design decisions
│   ├── STEP_BY_STEP_GUIDE.md    ← complete fresher walkthrough
│   ├── FLOW_DIAGRAMS.md         ← state machine & data flow
│   ├── WIRING.md                ← pins & optional external UART
│   ├── TESTING.md               ← how to verify everything works
│   └── GLOSSARY.md              ← terms for beginners
├── firmware/arduino_uart_parser/
│   ├── arduino_uart_parser.ino  ← main sketch
│   ├── uart_parser.h/.cpp       ← state machine parser
│   ├── protocol.h               ← command names
│   └── config.h                 ← baud rate, buffer sizes
└── host_tools/
    └── serial_tester.py         ← automated tests from PC
```

## Documentation index (read in this order)

| # | Document | Who it's for |
|---|----------|--------------|
| 1 | [STEP_BY_STEP_GUIDE.md](docs/STEP_BY_STEP_GUIDE.md) | Absolute beginners — install, upload, first command |
| 2 | [GLOSSARY.md](docs/GLOSSARY.md) | Unknown terms (UART, baud, frame, etc.) |
| 3 | [WIRING.md](docs/WIRING.md) | Hardware connections |
|  4 | [FLOW_DIAGRAMS.md](docs/FLOW_DIAGRAMS.md) | Visual flow of bytes and states |
| 5 | [DESIGN.md](docs/DESIGN.md) | Why we built it this way |
| 6 | [TESTING.md](docs/TESTING.md) | Serial Monitor + Python tests |

## Requirements

- Arduino Uno (or compatible ATmega328P board)
- USB cable
- Arduino IDE 2.x or 1.8.x
- Optional: Python 3 + `pyserial` for `host_tools/serial_tester.py`

## License

MIT — use freely for learning and teaching.
