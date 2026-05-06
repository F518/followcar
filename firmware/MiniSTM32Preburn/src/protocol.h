#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdbool.h>
#include <stdint.h>

#define PROTO_FRAME_LEN 22U
#define PROTO_SOF0 0xAAU
#define PROTO_SOF1 0x55U
#define PROTO_VER  0x01U

#define PROTO_TYPE_TRAINING      0x01U
#define PROTO_TYPE_FOLLOW_READY  0x02U
#define PROTO_TYPE_HEARTBEAT     0x04U
#define PROTO_TYPE_CMD_FOLLOW    0x10U

typedef struct {
    uint16_t seq;
    uint32_t ts_ms;
    uint16_t speed_01kmh;
    int16_t steer_01deg;
    uint16_t throttle_ref;
    uint8_t brake;
    uint8_t gear;
    uint8_t flags;
} ProtoFrame;

typedef struct {
    int16_t steer_01deg;
    uint16_t throttle_ref;
    uint8_t brake;
    uint8_t gear;
} FollowCommand;

void protocol_build_frame(uint8_t type, const ProtoFrame *frame, uint8_t out[PROTO_FRAME_LEN]);
bool protocol_parse_byte(uint8_t byte, FollowCommand *command_out);
uint16_t protocol_crc16_modbus(const uint8_t *data, uint16_t len);

#endif
