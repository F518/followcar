#include "actuator.h"
#include "board.h"
#include "protocol.h"

typedef enum {
    MODE_TRAINING = 0,
    MODE_FOLLOW = 1,
} AppMode;

static uint16_t g_seq;

static uint16_t next_seq(void)
{
    return g_seq++;
}

static int16_t fake_steer(uint32_t now)
{
    uint32_t phase = (now / 20U) % 200U;
    int32_t v = (phase < 100U) ? (int32_t)phase : (int32_t)(200U - phase);
    return (int16_t)((v * 4) - 200); /* -20.0 to +20.0 degrees in 0.1 deg units. */
}

static void send_status(uint8_t type, uint8_t command_seen)
{
    uint8_t buf[PROTO_FRAME_LEN];
    uint32_t now = millis();
    ProtoFrame frame = {
        .seq = next_seq(),
        .ts_ms = now,
        .speed_01kmh = 0,
        .steer_01deg = fake_steer(now),
        .throttle_ref = 0,
        .brake = (type == PROTO_TYPE_FOLLOW_READY) ? 1U : 0U,
        .gear = 3U,
        .flags = command_seen,
    };
    protocol_build_frame(type, &frame, buf);
    uart1_write(buf, PROTO_FRAME_LEN);
}

static void poll_uart(uint8_t *command_seen, uint32_t *last_cmd_ms)
{
    uint8_t b;
    FollowCommand cmd;
    while (uart1_read_byte(&b) != 0) {
        if (protocol_parse_byte(b, &cmd)) {
            if (cmd.throttle_ref > 1000U) {
                cmd.throttle_ref = 1000U;
            }
            actuator_apply(&cmd);
            *command_seen = 1U;
            *last_cmd_ms = millis();
        }
    }
}

static void handle_mode_button(AppMode *mode, uint8_t *command_seen)
{
    static uint8_t was_pressed;
    static uint32_t last_edge_ms;
    uint8_t pressed = button_mode_pressed() ? 1U : 0U;
    uint32_t now = millis();
    if (pressed && !was_pressed && (now - last_edge_ms) > 250U) {
        *mode = (*mode == MODE_TRAINING) ? MODE_FOLLOW : MODE_TRAINING;
        *command_seen = 0U;
        led_set(LED_COMMAND, false);
        last_edge_ms = now;
    }
    was_pressed = pressed;
}

int main(void)
{
    board_init();
    actuator_init();

    AppMode mode = MODE_TRAINING;
    uint32_t last_heartbeat_ms = 0;
    uint32_t last_status_ms = 0;
    uint32_t last_cmd_ms = 0;
    uint8_t command_seen = 0;

    led_set(LED_HEARTBEAT, true);
    delay_ms(100);
    led_set(LED_HEARTBEAT, false);

    while (1) {
        uint32_t now = millis();

        poll_uart(&command_seen, &last_cmd_ms);
        handle_mode_button(&mode, &command_seen);

        if ((now - last_heartbeat_ms) >= 500U) {
            last_heartbeat_ms = now;
            led_toggle(LED_HEARTBEAT);
        }

        if (command_seen != 0U && (now - last_cmd_ms) > 300U) {
            command_seen = 0U;
            led_set(LED_COMMAND, false);
        }

        if (mode == MODE_TRAINING) {
            if ((now - last_status_ms) >= 20U) {
                last_status_ms = now;
                send_status(PROTO_TYPE_TRAINING, command_seen);
            }
        } else {
            if ((now - last_status_ms) >= 100U) {
                last_status_ms = now;
                send_status(PROTO_TYPE_FOLLOW_READY, command_seen);
            }
        }
    }
}
