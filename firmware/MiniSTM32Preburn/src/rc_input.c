#include "rc_input.h"
#include "board.h"
#include "stm32f103x.h"

static uint8_t s_last_level;
static uint16_t s_rise_ticks;
static uint16_t s_pulse_us;
static uint32_t s_last_pulse_ms;

static void gpio_config_pin(GPIO_TypeDef *gpio, uint8_t pin, uint32_t mode_cnf)
{
    volatile uint32_t *reg = (pin < 8U) ? &gpio->CRL : &gpio->CRH;
    uint8_t shift = (uint8_t)((pin & 7U) * 4U);
    uint32_t value = *reg;
    value &= ~(0xFUL << shift);
    value |= (mode_cnf & 0xFUL) << shift;
    *reg = value;
}

void rc_input_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;

    /* PA1 receives a standard RC throttle pulse. Use pull-down while idle. */
    gpio_config_pin(GPIOA, 1U, 0x8U);
    GPIOA->BRR = 1UL << 1;

    TIM2->CR1 = 0;
    TIM2->PSC = 71U;       /* APB1 timer clock is 72 MHz, so CNT ticks at 1 MHz. */
    TIM2->ARR = 0xFFFFU;
    TIM2->CNT = 0;
    TIM2->EGR = TIM_EGR_UG;
    TIM2->CR1 = TIM_CR1_CEN;

    s_last_level = (GPIOA->IDR & (1UL << 1)) ? 1U : 0U;
    s_pulse_us = 0;
    s_last_pulse_ms = 0;
}

void rc_input_poll(void)
{
    uint8_t level = (GPIOA->IDR & (1UL << 1)) ? 1U : 0U;
    uint16_t now_ticks = (uint16_t)(TIM2->CNT & 0xFFFFU);

    if (level != 0U && s_last_level == 0U) {
        s_rise_ticks = now_ticks;
    } else if (level == 0U && s_last_level != 0U) {
        uint16_t width = (uint16_t)(now_ticks - s_rise_ticks);
        if (width >= 800U && width <= 2200U) {
            s_pulse_us = width;
            s_last_pulse_ms = millis();
        }
    }

    s_last_level = level;
}

bool rc_input_get_pulse_us(uint16_t *pulse_us)
{
    if (s_pulse_us == 0U || (millis() - s_last_pulse_ms) > RC_INPUT_TIMEOUT_MS) {
        return false;
    }

    *pulse_us = s_pulse_us;
    return true;
}
