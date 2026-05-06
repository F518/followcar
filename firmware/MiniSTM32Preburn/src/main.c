#include <stdint.h>

#include "board.h"
#include "throttle_adc.h"

#define HEARTBEAT_INTERVAL_MS 500U
#define REPORT_INTERVAL_MS 100U

static void uart_write_str(const char *s)
{
    while (*s != '\0') {
        uart1_write_byte((uint8_t)*s);
        s++;
    }
}

static void uart_write_u32(uint32_t v)
{
    char buf[10];
    uint8_t i = 0;

    if (v == 0U) {
        uart1_write_byte('0');
        return;
    }

    while (v != 0U && i < sizeof(buf)) {
        buf[i++] = (char)('0' + (v % 10U));
        v /= 10U;
    }

    while (i != 0U) {
        uart1_write_byte((uint8_t)buf[--i]);
    }
}

static void uart_write_percent_x10(uint16_t percent_x10)
{
    uart_write_u32(percent_x10 / 10U);
    uart1_write_byte('.');
    uart1_write_byte((uint8_t)('0' + (percent_x10 % 10U)));
}

static void send_throttle_report(const ThrottleSample *sample)
{
    uart_write_str("THR raw=");
    uart_write_u32(sample->raw);
    uart_write_str(" mv=");
    uart_write_u32(sample->millivolts);
    uart_write_str(" pct=");
    uart_write_percent_x10(sample->percent_x10);
    uart_write_str(" idle_mv=");
    uart_write_u32(THROTTLE_IDLE_MV);
    uart_write_str(" full_mv=");
    uart_write_u32(THROTTLE_FULL_MV);
    uart_write_str("\r\n");
}

int main(void)
{
    board_init();
    throttle_adc_init();

    uint32_t last_heartbeat_ms = 0;
    uint32_t last_report_ms = 0;

    uart_write_str("MiniSTM32Preburn v0.3.0 throttle-monitor ready\r\n");
    uart_write_str("Wire: pedal SIG -> 4.7k/10k -> PA1, driver GND -> STM32 GND\r\n");

    while (1) {
        uint32_t now = millis();

        if ((now - last_heartbeat_ms) >= HEARTBEAT_INTERVAL_MS) {
            last_heartbeat_ms = now;
            led_toggle(LED_HEARTBEAT);
        }

        if ((now - last_report_ms) >= REPORT_INTERVAL_MS) {
            last_report_ms = now;
            ThrottleSample sample = throttle_adc_read();
            led_set(LED_COMMAND, sample.percent_x10 > 50U);
            send_throttle_report(&sample);
        }
    }
}
