#ifndef RC_INPUT_H
#define RC_INPUT_H

#include <stdbool.h>
#include <stdint.h>

#define RC_INPUT_TIMEOUT_MS 120U

void rc_input_init(void);
void rc_input_poll(void);
bool rc_input_get_pulse_us(uint16_t *pulse_us);

#endif
