#include "uart_parser.h"
#include "protocol.h"
#include <string.h>

UartParser::UartParser()
    : state_(ST_WAIT_START), length_(0)
{
    reset();
}

void UartParser::reset()
{
    state_ = ST_WAIT_START;
    length_ = 0;
    buffer_[0] = '\0';
    frame_.command[0] = '\0';
    frame_.argument[0] = '\0';
    frame_.valid = false;
}

bool UartParser::feed(uint8_t byte)
{
    const char c = static_cast<char>(byte);

    switch (state_) {
    case ST_WAIT_START:
        if (c == FRAME_START) {
            length_ = 0;
            buffer_[0] = '\0';
            state_ = ST_READ_BODY;
        }
        break;

    case ST_READ_BODY:
        if (c == FRAME_END_CR) {
            buffer_[length_] = '\0';
            state_ = ST_WAIT_LF;
        } else if (length_ >= MAX_FRAME_LEN - 1) {
            state_ = ST_OVERFLOW;
        } else {
            buffer_[length_++] = c;
            buffer_[length_] = '\0';
        }
        break;

    case ST_WAIT_CR:
        /* unused — CR is handled inside ST_READ_BODY */
        break;

    case ST_WAIT_LF:
        if (c == FRAME_END_LF) {
            finalize_frame();
            state_ = ST_WAIT_START;
            return true;
        }
        state_ = ST_WAIT_START;
        break;

    case ST_OVERFLOW:
        if (c == FRAME_END_LF)
            reset();
        break;
    }

    return false;
}

void UartParser::split_command_argument()
{
    char *comma = strchr(frame_.command, ',');
    if (!comma) {
        frame_.argument[0] = '\0';
        return;
    }

    *comma = '\0';
    strncpy(frame_.argument, comma + 1, MAX_ARG_LEN - 1);
    frame_.argument[MAX_ARG_LEN - 1] = '\0';
}

void UartParser::finalize_frame()
{
    strncpy(frame_.command, buffer_, MAX_CMD_LEN - 1);
    frame_.command[MAX_CMD_LEN - 1] = '\0';
    frame_.argument[0] = '\0';
    frame_.valid = true;
    split_command_argument();
}
