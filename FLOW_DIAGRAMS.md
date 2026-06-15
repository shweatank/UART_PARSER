# Flow Diagrams

Visual maps for the UART parser. Read [GLOSSARY.md](GLOSSARY.md) if any term is unfamiliar.

---

## 1. End-to-end data flow

```mermaid
sequenceDiagram
    participant User as User / PC
    participant Serial as Serial (UART)
    participant Loop as loop()
    participant Parser as UartParser
    participant Dispatch as dispatch_command()
    participant Handler as handle_*()

    User->>Serial: $LED,ON\r\n
    loop Loop
        Serial->>Loop: Serial.available()
        Loop->>Serial: Serial.read() one byte
        Loop->>Parser: feed(byte)
    end
    Parser->>Parser: state machine completes frame
    Parser-->>Loop: true (frame ready)
    Loop->>Dispatch: dispatch_command(frame)
    Dispatch->>Handler: handle_led("ON")
    Handler->>Serial: $OK,LED ON\r\n
    Serial-->>User: response text
```

---

## 2. Parser state machine

This is the core of the project. Each **incoming byte** moves the parser to the next state.

```mermaid
stateDiagram-v2
    [*] --> ST_WAIT_START

    ST_WAIT_START --> ST_READ_BODY : byte is '$'
    ST_WAIT_START --> ST_WAIT_START : any other byte (ignored)

    ST_READ_BODY --> ST_READ_BODY : normal char appended to buffer
    ST_READ_BODY --> ST_WAIT_LF : byte is CR '\\r'
    ST_READ_BODY --> ST_OVERFLOW : buffer full (64 bytes)

    ST_WAIT_LF --> ST_WAIT_START : byte is LF '\\n' → frame complete
    ST_WAIT_LF --> ST_WAIT_START : wrong byte → discard frame

    ST_OVERFLOW --> ST_WAIT_START : byte is LF '\\n' → reset
    ST_OVERFLOW --> ST_OVERFLOW : still discarding
```

### Byte walk-through: `$PING\r\n`

| Step | Byte | State after | Buffer |
|------|------|-------------|--------|
| 1 | `$` | READ_BODY | `` |
| 2 | `P` | READ_BODY | `P` |
| 3 | `I` | READ_BODY | `PI` |
| 4 | `N` | READ_BODY | `PIN` |
| 5 | `G` | READ_BODY | `PING` |
| 6 | `\r` | WAIT_LF | `PING` |
| 7 | `\n` | WAIT_START | frame ready: cmd=`PING` |

---

## 3. Command dispatch flow

```mermaid
flowchart TD
    A[Frame complete] --> B{frame.command?}
    B -->|PING| C[handle_ping → $PONG]
    B -->|VER| D[handle_version → $OK,1.0.0]
    B -->|LED| E{argument ON or OFF?}
    E -->|ON| F[digitalWrite HIGH]
    E -->|OFF| G[digitalWrite LOW]
    E -->|other| H[$ERR,LED needs ON or OFF]
    F --> I[$OK,LED ON]
    G --> J[$OK,LED OFF]
    B -->|ECHO| K[handle_echo]
    B -->|HELP| L[print help lines]
    B -->|unknown| M[$ERR,unknown command]
```

---

## 4. Main program loop (Arduino)

```mermaid
flowchart LR
    subgraph setup_once["setup() — runs once"]
        S1[pinMode LED]
        S2[Serial.begin 115200]
        S3[print ready message]
    end

    subgraph loop_forever["loop() — runs forever"]
        L1{Serial.available?}
        L1 -->|no| L1
        L1 -->|yes| L2[read 1 byte]
        L2 --> L3[parser.feed]
        L3 --> L4{frame done?}
        L4 -->|no| L1
        L4 -->|yes| L5[dispatch_command]
        L5 --> L1
    end

    setup_once --> loop_forever
```

---

## 5. Frame format (ASCII diagram)

```
  $    P   I   N   G    ,   O   N   \r  \n
  │    └────── body ──────┘              │
  start                          end of frame
```

With argument:

```
  $    L   E   D    ,   O   N   \r  \n
       └── cmd ──┘   └── arg ──┘
```

---

## 6. Software module dependencies

```mermaid
flowchart BT
    INO[arduino_uart_parser.ino]
    UP[uart_parser.cpp]
    UPH[uart_parser.h]
    CFG[config.h]
    PRO[protocol.h]

    INO --> UP
    INO --> UPH
    INO --> CFG
    INO --> PRO
    UP --> UPH
    UPH --> CFG
```

---

## 7. Host test tool flow

```mermaid
flowchart TD
    START[serial_tester.py] --> OPEN[Open serial port 115200]
    OPEN --> WAIT[Sleep 2s - Arduino reset]
    WAIT --> TEST{For each test command}
    TEST --> SEND[Write $CMD\r\n]
    SEND --> READ[Read lines 0.5s]
    READ --> CHECK{Response matches?}
    CHECK -->|yes| PASS[print PASS]
    CHECK -->|no| FAIL[print FAIL]
    PASS --> TEST
    FAIL --> TEST
    TEST -->|done| SUMMARY[Print pass/fail count]
```

---

## ASCII fallback (if Mermaid does not render)

```
Bytes arrive → [WAIT $] → [READ body] → [WAIT \n] → dispatch → respond
```

Copy these diagrams into your notes and trace one `$ECHO,test` message by hand through each state.
