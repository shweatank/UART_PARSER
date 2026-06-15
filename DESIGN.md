# Design Document — Arduino Uno UART Parser

**Version:** 1.0.0  
**Target hardware:** Arduino Uno (ATmega328P)  
**Audience:** Freshers / interns / hobbyists  

---

## 1. Purpose

Build a small, readable **serial command parser** that:

1. Receives bytes on UART (USB serial on Uno)
2. Assembles them into **frames** using a **state machine**
3. Dispatches **commands** and sends **text responses**

Goals: teach embedded serial protocols without overwhelming beginners.

---

## 2. Scope

### In scope

- Frame format: `$COMMAND[,arg]\r\n`
- Commands: `PING`, `VER`, `LED`, `ECHO`, `HELP`
- Non-blocking `loop()` — process bytes as they arrive
- Configurable baud rate and buffer sizes
- Host Python test script

### Out of scope (future extensions)

- Checksums / CRC
- Binary protocols
- DMA, ring buffers, interrupt-driven RX (Uno uses polling — fine for learning)
- Multi-byte Unicode

---

## 3. System context

```mermaid
flowchart LR
    PC["PC / Serial Monitor\nor Python script"]
    USB["USB-UART bridge\n(ATmega16U2 on Uno)"]
    MCU["ATmega328P\nArduino firmware"]
    LED["Built-in LED\nPin 13"]

    PC <-->|"115200 baud ASCII"| USB
    USB <-->|"Serial (UART0)"| MCU
    MCU --> LED
```

On Arduino Uno, when you plug USB, the PC talks to the **same UART** used by `Serial` (pins 0/1 internally wired to the USB chip).

---

## 4. Protocol design

### 4.1 Why text frames?

| Approach | Pros | Cons |
|----------|------|------|
| **Text (`$PING\r\n`)** | Human-readable, easy in Serial Monitor | More bytes than binary |
| Binary (length + opcode) | Compact, fast | Harder to debug as a fresher |

We chose **text** so you can type commands by hand and see exactly what the device receives.

### 4.2 Frame grammar

```
frame   := '$' body CR LF
body    := command [ ',' argument ]
command := 1..16 ASCII letters/digits
argument:= 0..48 ASCII characters (no CR/LF)
```

**Examples**

```
$PING\r\n
$LED,ON\r\n
$ECHO,Hello World\r\n
```

### 4.3 Responses

All replies start with `$` for consistency:

| Pattern | Meaning |
|---------|---------|
| `$PONG` | Ping reply |
| `$OK,<detail>` | Success |
| `$ERR,<detail>` | Error |

---

## 5. Software architecture

```mermaid
flowchart TB
    subgraph main["arduino_uart_parser.ino"]
        SETUP[setup]
        LOOP[loop]
        DISP[dispatch_command]
        HAND[command handlers]
    end

    subgraph parser["uart_parser.cpp"]
        FEED[feed byte]
        FSM[state machine]
        FIN[finalize_frame]
    end

    SER[Hardware Serial]

    SER -->|read byte| LOOP
    LOOP --> FEED
    FEED --> FSM
    FSM -->|frame complete| FIN
    FIN --> DISP
    DISP --> HAND
    HAND -->|write response| SER
```

### 5.1 Modules

| File | Responsibility |
|------|----------------|
| `config.h` | Baud rate, buffer limits, debug flag |
| `protocol.h` | Command/response string constants |
| `uart_parser.h/.cpp` | **Pure parsing** — no hardware, no LEDs |
| `arduino_uart_parser.ino` | Hardware I/O + command dispatch |

**Separation of concerns:** the parser class does not know about LEDs. You can unit-test parsing logic separately (e.g. on desktop with mock bytes).

### 5.2 State machine (parser)

| State | Meaning |
|-------|---------|
| `ST_WAIT_START` | Ignore bytes until `$` |
| `ST_READ_BODY` | Copy bytes into buffer until `\r` |
| `ST_WAIT_LF` | Expect `\n` to complete frame |
| `ST_OVERFLOW` | Frame too long — discard until `\n` |

See [FLOW_DIAGRAMS.md](FLOW_DIAGRAMS.md) for the full diagram.

### 5.3 Command dispatch

`dispatch_command()` compares `frame.command` against known strings (`strcmp`) and calls a small handler. Unknown commands return `$ERR,unknown command`.

This is **table-driven** in spirit but written explicitly so beginners can read every branch.

---

## 6. Memory & performance (ATmega328P)

| Resource | Usage |
|----------|-------|
| RAM | ~130 bytes static (buffers + parser state) |
| Flash | Small sketch — well under Uno limits |
| CPU | Polling `Serial.available()` — OK at 115200 baud for short frames |

`MAX_FRAME_LEN = 64` prevents runaway strings from filling RAM.

---

## 7. Error handling

| Condition | Behavior |
|-----------|----------|
| Frame > 64 bytes | Enter overflow state, drop until `\n` |
| Unknown command | `$ERR,unknown command` |
| `LED` without ON/OFF | `$ERR,LED needs ON or OFF` |
| `ECHO` with empty arg | `$ERR,ECHO needs text` |

We **do not** crash or block — bad input gets a clear error response.

---

## 8. Configuration

Edit `config.h`:

```c
#define BAUD_RATE       115200
#define MAX_FRAME_LEN   64
#define PARSER_DEBUG    1   // 0 to disable debug prints
```

Host tools and Serial Monitor must use the **same baud rate**.

---

## 9. Testing strategy

1. **Manual** — Arduino Serial Monitor ([TESTING.md](TESTING.md))
2. **Automated** — `host_tools/serial_tester.py` sends frames and checks prefixes
3. **Visual** — `LED,ON` / `LED,OFF` confirms dispatch reaches hardware

---

## 10. Future improvements

- XOR checksum: `$CMD,arg*A3\r\n`
- `SoftwareSerial` on pins 2/3 for external GPS/module
- Command table struct array instead of `if/else` chain
- Interrupt + ring buffer for high throughput

---

## 11. References

- [Arduino Serial reference](https://www.arduino.cc/reference/en/language/functions/communication/serial/)
- [ATmega328P datasheet](https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-7810-Automotive-Microcontrollers-ATmega328P-Datasheet.pdf) — USART chapter
