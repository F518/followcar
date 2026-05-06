#ifndef BOARD_H
#define BOARD_H

#include <stdbool.h>
#include <stdint.h>

#define SYSCLK_HZ 72000000UL

#define LED_ACTIVE_LOW 1

typedef enum {
    LED_HEARTBEAT = 0,
    LED_COMMAND = 1,
} LedId;

void board_init(void);
uint32_t millis(void);
void delay_ms(uint32_t ms);

void led_set(LedId led, bool on);
void led_toggle(LedId led);

bool button_mode_pressed(void);

void uart1_write_byte(uint8_t b);
void uart1_write(const uint8_t *data, uint32_t len);
int uart1_read_byte(uint8_t *out);

#endif
