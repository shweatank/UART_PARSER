# Step-by-Step Guide (Freshers)

This guide assumes you have **never** used Arduino or serial ports before. Follow every step in order.

---

## What you will build

A program on Arduino Uno that listens for text commands like `$PING` and answers `$PONG`.

---

## Part A — Gather hardware & software

### A1. Hardware checklist

- [ ] Arduino Uno board
- [ ] USB A-to-B cable (Uno uses the square USB-B port)
- [ ] A computer (Windows, macOS, or Linux)

### A2. Install Arduino IDE

1. Go to [https://www.arduino.cc/en/software](https://www.arduino.cc/en/software)
2. Download **Arduino IDE 2.x** for your OS
3. Install and open it

### A3. Download this project

```bash
git clone https://github.com/YOUR_USERNAME/arduino_uart_parser.git
cd arduino_uart_parser
```

Or download the ZIP from GitHub and unzip it.

---

## Part B — Open the sketch

1. In Arduino IDE: **File → Open**
2. Navigate to:
   ```
   arduino_uart_parser/firmware/arduino_uart_parser/arduino_uart_parser.ino
   ```
3. The IDE opens the whole folder as a **sketch** with multiple tabs:
   - `arduino_uart_parser.ino` — main program
   - `uart_parser.cpp` / `uart_parser.h` — parser
   - `config.h`, `protocol.h`

---

## Part C — Connect the board

1. Plug Arduino Uno into USB
2. In IDE: **Tools → Board → Arduino Uno**
3. **Tools → Port** → select the new port
   - macOS: `/dev/cu.usbmodem...` or `/dev/cu.usbserial...`
   - Windows: `COM3`, `COM4`, etc.
   - Linux: `/dev/ttyACM0` or `/dev/ttyUSB0`

If no port appears, install the [CH340 driver](https://www.wch-ic.com/downloads/CH341SER_EXE.html) (clone boards) or try another cable (some cables are power-only).

---

## Part D — Upload firmware

1. Click the **Verify** (✓) button — fix any errors if shown
2. Click **Upload** (→)
3. Wait for `Done uploading`

The built-in LED may blink during upload — that is normal.

---

## Part E — Open Serial Monitor

1. **Tools → Serial Monitor** (or magnifying glass icon)
2. Set **baud rate** to **115200** (bottom-right dropdown)
3. Set **line ending** to **Newline** or **Both NL & CR**

You should see boot messages:

```
$OK,ready
$OK,send frames like $PING or $HELP
```

---

## Part F — Send your first commands

Type in the input box (do **not** type `\r\n` — the monitor adds line endings for you):

| Type this | Press Enter | Expected reply |
|-----------|-------------|----------------|
| `$PING` | ↵ | `$PONG` |
| `$VER` | ↵ | `$OK,1.0.0` |
| `$LED,ON` | ↵ | `$OK,LED ON` — LED on pin 13 lights up |
| `$LED,OFF` | ↵ | `$OK,LED OFF` |
| `$ECHO,Hello` | ↵ | `$OK,Hello` |
| `$HELP` | ↵ | command list |
| `$FOO` | ↵ | `$ERR,unknown command` |

**Congratulations** — you are parsing UART frames on a real microcontroller.

---

## Part G — Understand what happened (simple)

1. PC sends characters `$` `P` `I` `N` `G` then Enter
2. Arduino `loop()` reads **one byte at a time**
3. `UartParser` state machine:
   - sees `$` → start frame
   - collects `PING` → sees carriage return / newline → frame done
4. `dispatch_command()` sees command `PING` → calls `handle_ping()` → prints `$PONG`

Read [FLOW_DIAGRAMS.md](FLOW_DIAGRAMS.md) for pictures.

---

## Part H — Optional: test from Python

### H1. Install pyserial

```bash
pip install pyserial
```

### H2. Find your port

- macOS: `ls /dev/cu.*`
- Linux: `ls /dev/ttyACM* /dev/ttyUSB*`
- Windows: Device Manager → Ports (COM & LPT)

### H3. Run automated tests

```bash
cd arduino_uart_parser/host_tools
python3 serial_tester.py --port /dev/cu.usbmodem1101
```

Replace the port with yours. You should see six `PASS` lines.

### H4. Interactive mode

```bash
python3 serial_tester.py --port /dev/cu.usbmodem1101 --interactive
```

Type `PING` or `LED,ON` (without `$` — the script adds it).

---

## Part I — Common problems

| Problem | Fix |
|---------|-----|
| Garbled text | Baud must be **115200** on both sides |
| No response | Wrong port selected; re-plug USB |
| `$ERR,unknown command` | Typo in command name; must be uppercase |
| LED does not change | Send `$LED,ON` not `$LED on` (case matters) |
| Nothing in Serial Monitor | Close monitor before upload, then reopen |

---

## Part J — Next learning steps

1. Change `handle_echo()` to upper-case the text
2. Add `$STATUS` command that reports uptime (`millis()`)
3. Read [DESIGN.md](DESIGN.md) and draw the state machine on paper
4. Connect an external device to pins 0/1 (see [WIRING.md](WIRING.md)) — **disconnect USB serial first** or use SoftwareSerial on other pins

---

## Checklist — “I finished the tutorial”

- [ ] Uploaded sketch successfully
- [ ] `$PING` returns `$PONG`
- [ ] `$LED,ON` lights pin 13
- [ ] I can explain what `$`, `\r`, and `\n` do in a frame
- [ ] I read the state names in `uart_parser.h`

You are ready to extend the parser or connect real sensors over UART.
