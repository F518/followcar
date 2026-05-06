#include <stdbool.h>
#include <stdint.h>

#include "board.h"
#include "driver_control.h"
#include "protocol.h"
#include "rc_input.h"

#define UART_CMD_TIMEOUT_MS 300U
#define STATUS_INTERVAL_MS 100U
#define HEARTBEAT_INTERVAL_MS 500U

#define FLAG_CMD_SEEN  (1U << 0)
#define FLAG_ARMED     (1U << 1)
#define FLAG_RC_VALID  (1U << 2)
#define FLAG_DRIVING   (1U << 3)
#define FLAG_UART_SRC  (1U << 4)

static uint16_t g_seq;
static FollowCommand g_last_cmd;
static uint32_t g_last_cmd_ms;
static uint8_t g_command_seen;

static uint16_t next_seq(void)
{
    return g_seq++;
}

static bool rc_is_neutral(uint16_t pulse_us)
{
    return pulse_us >= (DRIVER_RC_MID_US - DRIVER_RC_DEADBAND_US) &&
           pulse_us <= (DRIVER_RC_MID_US + DRIVER_RC_DEADBAND_US);
}

static void send_status(uint8_t rc_valid)
{
    uint8_t buf[PROTO_FRAME_LEN];
    DriverStatus status = driver_control_get_status();
    uint8_t flags = 0;

    if (g_command_seen != 0U) {
        flags |= FLAG_CMD_SEEN;
    }
    if (status.armed) {
        flags |= FLAG_ARMED;
    }
    if (rc_valid != 0U) {
        flags |= FLAG_RC_VALID;
    }
    if (status.duty != 0U) {
        flags |= FLAG_DRIVING;
    }
    if (status.source_uart) {
        flags |= FLAG_UART_SRC;
    }

    ProtoFrame frame = {
        .seq = next_seq(),
        .ts_ms = millis(),
        .speed_01kmh = 0,
        .steer_01deg = 0,
        .throttle_ref = status.duty,
        .brake = status.stop_asserted ? 1U : 0U,
        .gear = status.duty == 0U ? DRIVER_GEAR_NEUTRAL :
                (status.reverse ? DRIVER_GEAR_REVERSE : DRIVER_GEAR_DRIVE),
        .flags = flags,
    };

    protocol_build_frame(PROTO_TYPE_TRAINING, &frame, buf);
    uart1_write(buf, PROTO_FRAME_LEN);
}

static void poll_uart(void)
{
    uint8_t b;
    FollowCommand cmd;

    while (uart1_read_byte(&b) != 0) {
        if (protocol_parse_byte(b, &cmd)) {
            if (cmd.throttle_ref > DRIVER_PWM_PERIOD) {
                cmd.throttle_ref = DRIVER_PWM_PERIOD;
            }
            if (cmd.gear != DRIVER_GEAR_REVERSE && cmd.gear != DRIVER_GEAR_NEUTRAL) {
                cmd.gear = DRIVER_GEAR_DRIVE;
            }
            g_last_cmd = cmd;
            g_last_cmd_ms = millis();
            g_command_seen = 1U;
        }
    }
}

static void handle_arm_button(uint8_t rc_valid, uint16_t rc_pulse_us)
{
    static uint8_t was_pressed;
    static uint32_t last_edge_ms;

    uint8_t pressed = button_mode_pressed() ? 1U : 0U;
    uint32_t now = millis();

    if (pressed != 0U && was_pressed == 0U && (now - last_edge_ms) > 250U) {
        if (driver_control_is_armed()) {
            driver_control_set_armed(false);
        } else if (rc_valid == 0U || rc_is_neutral(rc_pulse_us)) {
            driver_control_set_armed(true);
        } else {
            driver_control_stop();
            led_set(LED_COMMAND, true);
        }
        last_edge_ms = now;
    }

    was_pressed = pressed;
}

static void update_driver(uint8_t rc_valid, uint16_t rc_pulse_us)
{
    uint32_t now = millis();

    if (!driver_control_is_armed()) {
        driver_control_stop();
        return;
    }

    if (rc_valid != 0U) {
        driver_control_apply_rc(rc_pulse_us);
    } else if (g_command_seen != 0U && (now - g_last_cmd_ms) <= UART_CMD_TIMEOUT_MS) {
        driver_control_apply_uart(&g_last_cmd);
    } else {
        driver_control_stop();
    }
}

static void update_command_led(void)
{
    DriverStatus status = driver_control_get_status();

    if (!status.armed) {
        led_set(LED_COMMAND, false);
    } else if (status.duty == 0U) {
        led_set(LED_COMMAND, true);
    }
}

int main(void)
{
    board_init();
    rc_input_init();
    driver_control_init();

    uint32_t last_heartbeat_ms = 0;
    uint32_t last_status_ms = 0;
    uint16_t rc_pulse_us = 0;
    uint8_t rc_valid = 0;

    g_last_cmd = (FollowCommand){
        .steer_01deg = 0,
        .throttle_ref = 0,
        .brake = 1U,
        .gear = DRIVER_GEAR_NEUTRAL,
    };

    led_set(LED_HEARTBEAT, true);
    delay_ms(100);
    led_set(LED_HEARTBEAT, false);

    while (1) {
        uint32_t now = millis();

        rc_input_poll();
        poll_uart();

        rc_valid = rc_input_get_pulse_us(&rc_pulse_us) ? 1U : 0U;
        handle_arm_button(rc_valid, rc_pulse_us);
        update_driver(rc_valid, rc_pulse_us);

        if (g_command_seen != 0U && (now - g_last_cmd_ms) > UART_CMD_TIMEOUT_MS) {
            g_command_seen = 0U;
        }

        if ((now - last_heartbeat_ms) >= HEARTBEAT_INTERVAL_MS) {
            last_heartbeat_ms = now;
            led_toggle(LED_HEARTBEAT);
            DriverStatus status = driver_control_get_status();
            if (status.armed && status.duty != 0U) {
                led_toggle(LED_COMMAND);
            }
        }

        update_command_led();

        if ((now - last_status_ms) >= STATUS_INTERVAL_MS) {
            last_status_ms = now;
            send_status(rc_valid);
        }
    }
}
