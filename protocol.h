/*
 * protocol.h — command names and response helpers
 */
#ifndef PROTOCOL_H
#define PROTOCOL_H

#define PROTO_VERSION       "1.0.0"
#define FRAME_START         '$'
#define FRAME_END_CR        '\r'
#define FRAME_END_LF        '\n'

#define CMD_PING            "PING"
#define CMD_VER             "VER"
#define CMD_LED             "LED"
#define CMD_ECHO            "ECHO"
#define CMD_HELP            "HELP"

#define RSP_OK              "OK"
#define RSP_ERR             "ERR"
#define RSP_PONG            "PONG"

#endif
