# Wiring Guide — Arduino Uno UART

## Default setup (USB only — recommended for beginners)

No extra wiring required.

```
┌─────────────────┐
│   Arduino Uno   │
│                 │
│  [USB]──────────┼──── USB cable ──── PC
│                 │
│  LED (pin 13)   │  ← lights on $LED,ON
└─────────────────┘
```

When USB is connected:

- Your PC sends commands through the **USB-serial bridge** chip
- The ATmega328P receives them on **UART0** (same as `Serial` in code)
- Pins **0 (RX)** and **1 (TX)** are used internally — do not connect other devices to 0/1 while using USB serial for debugging

---

## Pin reference (ATmega328P / Arduino Uno)

| Arduino pin | MCU function | This project |
|-------------|--------------|--------------|
| USB | UART via 16U2 | **Primary** — Serial Monitor / Python |
| 0 | RX (UART0) | Used by USB bridge |
| 1 | TX (UART0) | Used by USB bridge |
| 13 | Digital out | **STATUS_LED** — `$LED,ON/OFF` |
| GND | Ground | Reference for external modules |
| 5V | Power out | Max ~450 mA — check module current |

---

## Optional: external UART device (GPS, Bluetooth, another MCU)

**Warning:** Pins 0 and 1 conflict with USB programming and Serial Monitor. For learning, use **SoftwareSerial** on other pins (future extension) or disconnect USB after upload and power Uno separately.

### Wiring another 3.3 V / 5 V UART module to hardware UART

```
External device          Arduino Uno
──────────────          ───────────
    TX  ──────────────►  Pin 0 (RX)   device TX → Arduino RX
    RX  ◄──────────────  Pin 1 (TX)   device TX ← Arduino TX
   GND  ──────────────   GND
   VCC  ──────────────   5V (only if module is 5 V tolerant!)
```

**Rules**

1. **Common ground** — always connect GND together
2. **Voltage levels** — Uno GPIO is 5 V; 3.3 V modules may need a level shifter
3. **Cross TX/RX** — transmitter of one side goes to receiver of the other
4. **Same baud rate** — both sides must use 115200 (or change `config.h`)

---

## LED indicator

Built-in LED on **pin 13**:

| Command | Pin 13 |
|---------|--------|
| `$LED,ON` | HIGH (LED on) |
| `$LED,OFF` | LOW (LED off) |

Optional external LED (with 220 Ω resistor):

```
Pin 13 ──[ 220Ω ]──► LED anode (+)
LED cathode (-) ──► GND
```

---

## Power options

| Source | Use case |
|--------|----------|
| USB | Development + Serial Monitor |
| Barrel jack 7–12 V | Standalone with external UART |
| 5V pin | Power small peripherals (mind current limit) |

---

## Troubleshooting wiring

| Symptom | Check |
|---------|-------|
| Garbage characters | TX/RX swapped? Wrong baud? |
| No data | GND connected? Correct port? |
| Module gets hot | Wrong voltage (5 V into 3.3 V-only pin) |
| Upload fails | Disconnect devices from pins 0/1 during upload |

See [STEP_BY_STEP_GUIDE.md](STEP_BY_STEP_GUIDE.md) for software-side fixes.
