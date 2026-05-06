#include "throttle_adc.h"
#include "board.h"
#include "stm32f103x.h"

static void gpio_config_pin(GPIO_TypeDef *gpio, uint8_t pin, uint32_t mode_cnf)
{
    volatile uint32_t *reg = (pin < 8U) ? &gpio->CRL : &gpio->CRH;
    uint8_t shift = (uint8_t)((pin & 7U) * 4U);
    uint32_t value = *reg;
    value &= ~(0xFUL << shift);
    value |= (mode_cnf & 0xFUL) << shift;
    *reg = value;
}

static uint16_t percent_from_mv(uint16_t mv)
{
    if (mv <= THROTTLE_IDLE_MV) {
        return 0;
    }
    if (mv >= THROTTLE_FULL_MV) {
        return 1000U;
    }

    return (uint16_t)(((uint32_t)(mv - THROTTLE_IDLE_MV) * 1000U) /
                      (THROTTLE_FULL_MV - THROTTLE_IDLE_MV));
}

void throttle_adc_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_ADC1EN;

    /* PA1 = ADC1_IN1. Analog input mode disconnects the digital input buffer. */
    gpio_config_pin(GPIOA, 1U, 0x0U);

    ADC1->CR1 = 0;
    ADC1->CR2 = 0;
    ADC1->SMPR1 = 0;
    ADC1->SMPR2 = 7UL << 3; /* Channel 1 sample time: 239.5 ADC cycles. */
    ADC1->SQR1 = 0;
    ADC1->SQR2 = 0;
    ADC1->SQR3 = 1U;

    ADC1->CR2 |= ADC_CR2_ADON | ADC_CR2_EXTSEL_SWSTART | ADC_CR2_EXTTRIG;
    delay_ms(1);

    ADC1->CR2 |= ADC_CR2_RSTCAL;
    while ((ADC1->CR2 & ADC_CR2_RSTCAL) != 0U) {
    }
    ADC1->CR2 |= ADC_CR2_CAL;
    while ((ADC1->CR2 & ADC_CR2_CAL) != 0U) {
    }
}

ThrottleSample throttle_adc_read(void)
{
    ADC1->SQR3 = 1U;
    ADC1->CR2 |= ADC_CR2_ADON;
    ADC1->CR2 |= ADC_CR2_SWSTART;

    while ((ADC1->SR & ADC_SR_EOC) == 0U) {
    }

    uint16_t raw = (uint16_t)(ADC1->DR & 0x0FFFU);
    uint16_t mv = (uint16_t)(((uint32_t)raw * THROTTLE_ADC_VREF_MV) /
                             THROTTLE_ADC_MAX_COUNTS);

    ThrottleSample sample = {
        .raw = raw,
        .millivolts = mv,
        .percent_x10 = percent_from_mv(mv),
    };

    return sample;
}
