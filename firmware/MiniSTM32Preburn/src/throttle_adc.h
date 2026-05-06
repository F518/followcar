#ifndef THROTTLE_ADC_H
#define THROTTLE_ADC_H

#include <stdint.h>

#define THROTTLE_ADC_MAX_COUNTS 4095U
#define THROTTLE_ADC_VREF_MV 3300U

/* Measured on the real pedal/controller chain. */
#define THROTTLE_IDLE_MV 890U
#define THROTTLE_FULL_MV 2580U

typedef struct {
    uint16_t raw;
    uint16_t millivolts;
    uint16_t percent_x10;
} ThrottleSample;

void throttle_adc_init(void);
ThrottleSample throttle_adc_read(void);

#endif
