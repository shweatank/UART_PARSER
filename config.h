/*
 * config.h — UART parser settings for Arduino Uno
 *
 * Change BAUD_RATE here if your serial monitor / host tool uses another speed.
 * Arduino Uno has one hardware UART on pins 0 (RX) and 1 (TX).
 */
#ifndef CONFIG_H
#define CONFIG_H

#define BAUD_RATE           115200
#define MAX_FRAME_LEN       64
#define MAX_CMD_LEN         16
#define MAX_ARG_LEN         48

/* Built-in LED on pin 13 — used by LED ON / LED OFF commands */
#define STATUS_LED_PIN      LED_BUILTIN

/* Set to 1 to print parser debug lines on Serial (good for learning) */
#define PARSER_DEBUG        1

#endif
