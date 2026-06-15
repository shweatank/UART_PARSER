/*
 * uart_parser.h — byte-by-byte UART frame parser (state machine)
 *
 * Frame format (ASCII, easy to type in Serial Monitor):
 *
 *   $COMMAND[,argument]\r\n
 *
 * Examples:
 *   $PING\r\n
 *   $LED,ON\r\n
 *   $ECHO,Hello\r\n
 */
#ifndef UART_PARSER_H
#define UART_PARSER_H

#include <Arduino.h>
#include "config.h"

enum ParserState {
    ST_WAIT_START = 0,
    ST_READ_BODY,
    ST_WAIT_CR,
    ST_WAIT_LF,
    ST_OVERFLOW
};

struct ParsedFrame {
    char command[MAX_CMD_LEN];
    char argument[MAX_ARG_LEN];
    bool valid;
};

class UartParser {
public:
    UartParser();

    /* Feed one received byte; returns true when a full frame is ready */
    bool feed(uint8_t byte);

    /* Access last parsed frame (valid until next complete frame) */
    const ParsedFrame &frame() const { return frame_; }

    void reset();

private:
    ParserState state_;
    char buffer_[MAX_FRAME_LEN];
    uint8_t length_;
    ParsedFrame frame_;

    void finalize_frame();
    void split_command_argument();
};

#endif
