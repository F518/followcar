#include "driver_control.h"
#include "stm32f103x.h"

#define DRIVER_REVERSE_ACTIVE_LOW 1U
#define DRIVER_STOP_ACTIVE_LOW 1U
#define DRIVER_RC_FORWARD_LOW_PULSE 1U

static bool s_armed;
static DriverStatus s_status;

static void gpio_config_pin(GPIO_TypeDef *gpio, uint8_t pin, uint32_t mode_cnf)
{
    volatile uint32_t *reg = (pin < 8U) ? &gpio->CRL : &gpio->CRH;
    uint8_t shift = (uint8_t)((pin & 7U) * 4U);
    uint32_t value = *reg;
    value &= ~(0xFUL << shift);
    value |= (mode_cnf & 0xFUL) << shift;
    *reg = value;
}

static void gpio_write(GPIO_TypeDef *gpio, uint8_t pin, bool high)
{
    if (high) {
        gpio->BSRR = 1UL << pin;
    } else {
        gpio->BRR = 1UL << pin;
    }
}

static void set_reverse_line(bool reverse)
{
    bool high = !reverse;
#if DRIVER_REVERSE_ACTIVE_LOW
    high = !reverse;
#else
    high = reverse;
#endif
    gpio_write(GPIOB, 13U, high);
}

static void set_stop_line(bool asserted)
{
    bool high = !asserted;
#if DRIVER_STOP_ACTIVE_LOW
    high = !asserted;
#else
    high = asserted;
#endif
    gpio_write(GPIOB, 14U, high);
}

static uint16_t clamp_duty(uint16_t duty)
{
    if (duty > DRIVER_SAFE_MAX_DUTY) {
        return DRIVER_SAFE_MAX_DUTY;
    }
    return duty;
}

static uint16_t scale_delta_to_duty(uint16_t delta_us, uint16_t span_us)
{
    uint32_t duty = ((uint32_t)delta_us * DRIVER_PWM_PERIOD) / span_us;
    if (duty > DRIVER_PWM_PERIOD) {
        duty = DRIVER_PWM_PERIOD;
    }
    return clamp_duty((uint16_t)duty);
}

static void apply_output(uint16_t duty, bool reverse, bool stop, bool source_rc, bool source_uart)
{
    duty = clamp_duty(duty);

    if (!s_armed || stop || duty == 0U) {
        TIM3->CCR1 = 0;
        TIM3->CCR2 = 0;
        set_stop_line(true);
        s_status.stop_asserted = true;
        s_status.duty = 0;
    } else {
        set_reverse_line(reverse);
        TIM3->CCR1 = duty;
        TIM3->CCR2 = duty;
        set_stop_line(false);
        s_status.stop_asserted = false;
        s_status.duty = duty;
    }

    s_status.armed = s_armed;
    s_status.reverse = reverse;
    s_status.source_rc = source_rc;
    s_status.source_uart = source_uart;
}

void driver_control_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN | RCC_APB2ENR_IOPAEN | RCC_APB2ENR_IOPBEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;

    /* PA6/PA7: TIM3_CH1/CH2 PWM, 1 kHz, same duty on both channels. */
    gpio_config_pin(GPIOA, 6U, 0xBU);
    gpio_config_pin(GPIOA, 7U, 0xBU);

    /* PB13 reverse and PB14 stop mimic the reference board's open-drain IO. */
    gpio_config_pin(GPIOB, 13U, 0x6U);
    gpio_config_pin(GPIOB, 14U, 0x6U);

    TIM3->CR1 = 0;
    TIM3->PSC = 71U;
    TIM3->ARR = DRIVER_PWM_PERIOD - 1U;
    TIM3->CCR1 = 0;
    TIM3->CCR2 = 0;
    TIM3->CCMR1 = (6UL << 4) | TIM_CCMR1_OC1PE | (6UL << 12) | TIM_CCMR1_OC2PE;
    TIM3->CCER = TIM_CCER_CC1E | TIM_CCER_CC2E;
    TIM3->EGR = TIM_EGR_UG;
    TIM3->CR1 = TIM_CR1_ARPE | TIM_CR1_CEN;

    s_armed = false;
    s_status = (DriverStatus){0};
    set_reverse_line(false);
    driver_control_stop();
}

void driver_control_set_armed(bool armed)
{
    s_armed = armed;
    if (!armed) {
        driver_control_stop();
    } else {
        s_status.armed = true;
    }
}

bool driver_control_is_armed(void)
{
    return s_armed;
}

void driver_control_stop(void)
{
    apply_output(0U, s_status.reverse, true, false, false);
}

void driver_control_apply_rc(uint16_t pulse_us)
{
    bool reverse = false;
    uint16_t duty = 0;

    if (pulse_us < DRIVER_RC_MIN_US) {
        pulse_us = DRIVER_RC_MIN_US;
    } else if (pulse_us > DRIVER_RC_MAX_US) {
        pulse_us = DRIVER_RC_MAX_US;
    }

    if (pulse_us < (DRIVER_RC_MID_US - DRIVER_RC_DEADBAND_US)) {
#if DRIVER_RC_FORWARD_LOW_PULSE
        reverse = false;
#else
        reverse = true;
#endif
        duty = scale_delta_to_duty((uint16_t)(DRIVER_RC_MID_US - pulse_us),
                                   (uint16_t)(DRIVER_RC_MID_US - DRIVER_RC_MIN_US));
    } else if (pulse_us > (DRIVER_RC_MID_US + DRIVER_RC_DEADBAND_US)) {
#if DRIVER_RC_FORWARD_LOW_PULSE
        reverse = true;
#else
        reverse = false;
#endif
        duty = scale_delta_to_duty((uint16_t)(pulse_us - DRIVER_RC_MID_US),
                                   (uint16_t)(DRIVER_RC_MAX_US - DRIVER_RC_MID_US));
    }

    s_status.rc_pulse_us = pulse_us;
    apply_output(duty, reverse, false, true, false);
}

void driver_control_apply_uart(const FollowCommand *cmd)
{
    bool reverse = (cmd->gear == DRIVER_GEAR_REVERSE);
    bool stop = (cmd->brake != 0U) ||
                (cmd->gear == DRIVER_GEAR_NEUTRAL) ||
                (cmd->throttle_ref == 0U);
    uint16_t duty = clamp_duty(cmd->throttle_ref);

    apply_output(duty, reverse, stop, false, true);
}

DriverStatus driver_control_get_status(void)
{
    return s_status;
}
