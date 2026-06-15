# Testing Guide

How to verify the UART parser works correctly.

---

## 1. Pre-test checklist

- [ ] Sketch uploaded without errors
- [ ] Board: Arduino Uno
- [ ] Baud: **115200**
- [ ] USB cable supports data (not charge-only)

---

## 2. Manual tests (Serial Monitor)

Open Serial Monitor → 115200 baud → line ending **Newline** or **Both NL & CR**.

### Test matrix

| ID | Input | Expected output | Pass? |
|----|-------|-----------------|-------|
| T1 | `$PING` | `$PONG` | ☐ |
| T2 | `$VER` | `$OK,1.0.0` | ☐ |
| T3 | `$LED,ON` | `$OK,LED ON` + LED on | ☐ |
| T4 | `$LED,OFF` | `$OK,LED OFF` + LED off | ☐ |
| T5 | `$ECHO,test` | `$OK,test` | ☐ |
| T6 | `$HELP` | multiple help lines | ☐ |
| T7 | `$BAD` | `$ERR,unknown command` | ☐ |
| T8 | `PING` (no `$`) | ignored or no valid response | ☐ |
| T9 | `$LED,MAYBE` | `$ERR,LED needs ON or OFF` | ☐ |

### Debug mode

With `PARSER_DEBUG 1` in `config.h`, each valid frame prints:

```
[dbg] cmd=PING arg=
```

Re-upload after changing `config.h`.

---

## 3. Automated tests (Python)

### Install dependency

```bash
pip install pyserial
```

### Run

```bash
cd host_tools
python3 serial_tester.py --port YOUR_PORT_HERE
```

Example macOS:

```bash
python3 serial_tester.py --port /dev/cu.usbmodem1101
```

Example Windows:

```bash
python3 serial_tester.py --port COM3
```

### Expected output

```
Connected to /dev/cu.usbmodem1101 @ 115200
Boot messages: $OK,ready | $OK,send frames like $PING or $HELP
[PASS] $PING -> $PONG
[PASS] $VER -> $OK,1.0.0
[PASS] $LED,ON -> [dbg] cmd=LED arg=ON | $OK,LED ON
...
6 passed, 0 failed
```

Exit code `0` = all passed.

### Interactive mode

```bash
python3 serial_tester.py --port YOUR_PORT --interactive
```

---

## 4. Stress / edge cases

| Test | How | Expected |
|------|-----|----------|
| Long frame | Send 70+ chars after `$` | Ignored (overflow), no crash |
| Rapid PING | Send `$PING` quickly 20× | 20× `$PONG` |
| Partial frame | Send `$PI` wait 5s send `NG` | Still parses as `$PING` |

---

## 5. Regression after code changes

1. Run full Serial Monitor test matrix (section 2)
2. Run `serial_tester.py`
3. Confirm LED toggles on T3/T4

---

## 6. Recording results

Template for lab reports:

```
Date:
Board:
Port:
IDE version:
T1-T9: pass/fail notes
Python script: pass/fail
Notes:
```

---

## 7. When tests fail

| Failure | Likely cause |
|---------|--------------|
| All tests timeout | Wrong port; baud mismatch |
| T8 responds wrongly | Parser should ignore frames without `$` |
| Garbled text | Baud not 115200 |
| T3 pass but no LED | Wrong board or LED pin remap |

See [STEP_BY_STEP_GUIDE.md](STEP_BY_STEP_GUIDE.md) Part I.
