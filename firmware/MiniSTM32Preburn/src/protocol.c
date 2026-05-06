#include "protocol.h"

enum {
    RX_WAIT_SOF0 = 0,
    RX_WAIT_SOF1,
    RX_PAYLOAD,
};

static uint8_t s_state = RX_WAIT_SOF0;
static uint8_t s_buf[PROTO_FRAME_LEN];
static uint8_t s_idx;

static void put_u16(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)(v & 0xFFU);
    p[1] = (uint8_t)(v >> 8);
}

static void put_i16(uint8_t *p, int16_t v)
{
    put_u16(p, (uint16_t)v);
}

static void put_u32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v & 0xFFU);
    p[1] = (uint8_t)((v >> 8) & 0xFFU);
    p[2] = (uint8_t)((v >> 16) & 0xFFU);
    p[3] = (uint8_t)(v >> 24);
}

static uint16_t get_u16(const uint8_t *p)
{
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}

static int16_t get_i16(const uint8_t *p)
{
    return (int16_t)get_u16(p);
}

uint16_t protocol_crc16_modbus(const uint8_t *data, uint16_t len)
{
    uint16_t crc = 0xFFFFU;
    for (uint16_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (uint8_t bit = 0; bit < 8; bit++) {
            if ((crc & 1U) != 0U) {
                crc = (uint16_t)((crc >> 1) ^ 0xA001U);
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}

void protocol_build_frame(uint8_t type, const ProtoFrame *frame, uint8_t out[PROTO_FRAME_LEN])
{
    out[0] = PROTO_SOF0;
    out[1] = PROTO_SOF1;
    out[2] = PROTO_VER;
    out[3] = type;
    put_u16(&out[4], frame->seq);
    put_u32(&out[6], frame->ts_ms);
    put_u16(&out[10], frame->speed_01kmh);
    put_i16(&out[12], frame->steer_01deg);
    put_u16(&out[14], frame->throttle_ref);
    out[16] = frame->brake;
    out[17] = frame->gear;
    out[18] = frame->flags;
    out[19] = 0;
    put_u16(&out[20], protocol_crc16_modbus(&out[2], 18));
}

static bool parse_complete_frame(FollowCommand *command_out)
{
    if (s_buf[2] != PROTO_VER || s_buf[3] != PROTO_TYPE_CMD_FOLLOW) {
        return false;
    }
    uint16_t crc_recv = get_u16(&s_buf[20]);
    uint16_t crc_calc = protocol_crc16_modbus(&s_buf[2], 18);
    if (crc_recv != crc_calc) {
        return false;
    }
    command_out->steer_01deg = get_i16(&s_buf[12]);
    command_out->throttle_ref = get_u16(&s_buf[14]);
    command_out->brake = s_buf[16] ? 1U : 0U;
    command_out->gear = s_buf[17];
    return true;
}

bool protocol_parse_byte(uint8_t byte, FollowCommand *command_out)
{
    switch (s_state) {
    case RX_WAIT_SOF0:
        if (byte == PROTO_SOF0) {
            s_buf[0] = byte;
            s_state = RX_WAIT_SOF1;
        }
        break;
    case RX_WAIT_SOF1:
        if (byte == PROTO_SOF1) {
            s_buf[1] = byte;
            s_idx = 2;
            s_state = RX_PAYLOAD;
        } else {
            s_state = (byte == PROTO_SOF0) ? RX_WAIT_SOF1 : RX_WAIT_SOF0;
        }
        break;
    case RX_PAYLOAD:
        s_buf[s_idx++] = byte;
        if (s_idx >= PROTO_FRAME_LEN) {
            s_state = RX_WAIT_SOF0;
            return parse_complete_frame(command_out);
        }
        break;
    default:
        s_state = RX_WAIT_SOF0;
        break;
    }
    return false;
}
