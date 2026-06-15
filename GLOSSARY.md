# Glossary for Freshers

Short definitions for terms used in this project.

---

## A

**Arduino** — Open-source electronics platform; **Arduino Uno** is a common board with ATmega328P microcontroller.

**ASCII** — Text encoding where each character is one byte (e.g. `'A'` = 65). Our protocol uses ASCII text.

**Argument** — Optional data after the command, e.g. in `$LED,ON` the argument is `ON`.

**ATmega328P** — The microcontroller chip on Arduino Uno that runs your program.

---

## B

**Baud rate** — Serial speed in symbols per second. We use **115200** — both PC and Arduino must match.

**Binary** — Data as raw bytes (not human-readable text). Our protocol is **not** binary.

**Bootloader** — Small program that lets you upload new sketches over USB.

**Buffer** — Fixed-size memory array that holds incoming characters until a full frame is ready.

---

## C

**Command** — The action name in a frame, e.g. `PING`, `LED`, `ECHO`.

**Compile / Upload** — Translate your code to machine instructions and send them to the board.

**CR (`\r`)** — Carriage return character; part of our frame ending.

---

## D

**Dispatch** — After parsing, calling the right handler function for a command.

**Digital I/O** — Pin set HIGH (5 V) or LOW (0 V). LED on pin 13 uses this.

---

## E

**Embedded** — Software that runs on a microcontroller, not a full PC.

**Echo** — Send data back; `$ECHO,Hi` returns `$OK,Hi`.

---

## F

**Firmware** — Program stored on the microcontroller (our `.ino` sketch).

**Frame** — One complete message: `$...body...\r\n`.

**FSM (Finite State Machine)** — Code that moves between states (`WAIT_START`, `READ_BODY`, …) based on each input byte.

---

## G

**GPIO** — General Purpose Input/Output pins on the chip.

**GND (Ground)** — 0 V reference; must be shared between connected devices.

---

## H

**Handler** — Function that runs one command, e.g. `handle_ping()`.

**Hardware UART** — Built-in serial peripheral in the chip (USART on ATmega328P).

---

## L

**LF (`\n`)** — Line feed (newline); completes our frame with CR.

**Loop** — `loop()` in Arduino runs forever after `setup()`.

---

## M

**Microcontroller (MCU)** — Small chip that runs one program, reads pins, talks UART.

---

## P

**Parser** — Code that turns a stream of bytes into structured commands.

**Polling** — Repeatedly checking `Serial.available()` — simple, good for learning.

**Protocol** — Agreed rules for how host and device format messages.

---

## R

**RX (Receive)** — Input pin for incoming serial data (Arduino pin 0).

**Response** — Message sent back, e.g. `$PONG`, `$OK,...`, `$ERR,...`.

---

## S

**Serial / UART** — Sending bytes one after another over a wire (or USB).

**Sketch** — Arduino project folder (`.ino` + other files).

**State machine** — See FSM.

---

## T

**TX (Transmit)** — Output pin for outgoing serial data (Arduino pin 1).

---

## U

**UART** — Universal Asynchronous Receiver-Transmitter; hardware for serial without a shared clock line.

**USB** — How Uno connects to PC; includes a serial port used by Arduino IDE.

**Upload** — Flashing firmware to the board.

---

## V

**Volatile** — (Advanced) Variables changed by interrupts; not critical in this simple project.

---

## Quick reference — frame anatomy

```
$  LED  ,  ON  \r  \n
│   │      │        └── frame end
│   │      └── argument
│   └── command
└── frame start
```

---

## Where to learn more

- [STEP_BY_STEP_GUIDE.md](STEP_BY_STEP_GUIDE.md) — hands-on
- [FLOW_DIAGRAMS.md](FLOW_DIAGRAMS.md) — pictures
- [DESIGN.md](DESIGN.md) — why we chose this design
