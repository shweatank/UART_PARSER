/*
 * Arduino Uno — UART command parser
 *
 * Open Serial Monitor at 115200 baud, set line ending to "Carriage return" or
 * "Both NL & CR", then send:
 *   $PING
 *   $LED,ON
 *   $ECHO,Hello
 *   $HELP
 *
 * See docs/STEP_BY_STEP_GUIDE.md for full instructions.
 */
#include "config.h"
#include "protocol.h"
#include "uart_parser.h"

UartParser parser;

static void send_response(const char *status, const char *detail)
{
    Serial.print(F("$"));
    Serial.print(status);
    if (detail && detail[0] != '\0') {
        Serial.print(F(","));
        Serial.print(detail);
    }
    Serial.print(F("\r\n"));
}

static void handle_ping()
{
    send_response(RSP_PONG, nullptr);
}

static void handle_version()
{
    send_response(RSP_OK, PROTO_VERSION);
}

static void handle_led(const char *arg)
{
    if (strcmp(arg, "ON") == 0) {
        digitalWrite(STATUS_LED_PIN, HIGH);
        send_response(RSP_OK, "LED ON");
    } else if (strcmp(arg, "OFF") == 0) {
        digitalWrite(STATUS_LED_PIN, LOW);
        send_response(RSP_OK, "LED OFF");
    } else {
        send_response(RSP_ERR, "LED needs ON or OFF");
    }
}

static void handle_echo(const char *arg)
{
    if (arg[0] == '\0') {
        send_response(RSP_ERR, "ECHO needs text");
        return;
    }
    send_response(RSP_OK, arg);
}

static void handle_help()
{
    Serial.println(F("$HELP,commands:"));
    Serial.println(F("  $PING"));
    Serial.println(F("  $VER"));
    Serial.println(F("  $LED,ON | $LED,OFF"));
    Serial.println(F("  $ECHO,<text>"));
    Serial.println(F("  $HELP"));
}

static void dispatch_command(const ParsedFrame &frame)
{
#if PARSER_DEBUG
    Serial.print(F("[dbg] cmd="));
    Serial.print(frame.command);
    Serial.print(F(" arg="));
    Serial.println(frame.argument);
#endif

    if (strcmp(frame.command, CMD_PING) == 0) {
        handle_ping();
    } else if (strcmp(frame.command, CMD_VER) == 0) {
        handle_version();
    } else if (strcmp(frame.command, CMD_LED) == 0) {
        handle_led(frame.argument);
    } else if (strcmp(frame.command, CMD_ECHO) == 0) {
        handle_echo(frame.argument);
    } else if (strcmp(frame.command, CMD_HELP) == 0) {
        handle_help();
    } else {
        send_response(RSP_ERR, "unknown command");
    }
}

void setup()
{
    pinMode(STATUS_LED_PIN, OUTPUT);
    digitalWrite(STATUS_LED_PIN, LOW);

    Serial.begin(BAUD_RATE);
    while (!Serial) {
        /* wait for USB serial on Leonardo/Micro; harmless on Uno */
    }

    Serial.println(F("$OK,ready"));
    Serial.println(F("$OK,send frames like $PING or $HELP"));
}

void loop()
{
    while (Serial.available() > 0) {
        const uint8_t byte_in = static_cast<uint8_t>(Serial.read());
        if (parser.feed(byte_in)) {
            if (parser.frame().valid)
                dispatch_command(parser.frame());
        }
    }
}
