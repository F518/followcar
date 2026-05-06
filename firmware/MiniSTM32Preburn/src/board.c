#include "board.h"
#include "stm32f103x.h"

static volatile uint32_t g_ms;

static void gpio_config_pin(GPIO_TypeDef *gpio, uint8_t pin, uint32_t mode_cnf)
{
    volatile uint32_t *reg = (pin < 8) ? &gpio->CRL : &gpio->CRH;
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

static bool gpio_read(GPIO_TypeDef *gpio, uint8_t pin)
{
    return (gpio->IDR & (1UL << pin)) != 0;
}

void SysTick_Handler(void)
{
    g_ms++;
}

uint32_t millis(void)
{
    return g_ms;
}

void delay_ms(uint32_t ms)
{
    uint32_t start = millis();
    while ((millis() - start) < ms) {
        __asm volatile ("nop");
    }
}

static void clock_init(void)
{
    FLASH->ACR = FLASH_ACR_PRFTBE | FLASH_ACR_LATENCY_2;

    RCC->CR |= RCC_CR_HSEON;
    while ((RCC->CR & RCC_CR_HSERDY) == 0) {
    }

    RCC->CFGR = RCC_CFGR_HPRE_DIV1 |
                RCC_CFGR_PPRE1_DIV2 |
                RCC_CFGR_PPRE2_DIV1 |
                RCC_CFGR_ADCPRE_DIV6 |
                RCC_CFGR_PLLSRC_HSE |
                RCC_CFGR_PLLMULL9;

    RCC->CR |= RCC_CR_PLLON;
    while ((RCC->CR & RCC_CR_PLLRDY) == 0) {
    }

    RCC->CFGR = (RCC->CFGR & ~0x3UL) | RCC_CFGR_SW_PLL;
    while ((RCC->CFGR & (0x3UL << 2)) != RCC_CFGR_SWS_PLL) {
    }
}

static void gpio_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN |
                    RCC_APB2ENR_IOPAEN |
                    RCC_APB2ENR_IOPCEN |
                    RCC_APB2ENR_IOPDEN;

    /* LED0 PA8 and LED1 PD2, 2 MHz push-pull output. */
    gpio_config_pin(GPIOA, 8, 0x2);
    gpio_config_pin(GPIOD, 2, 0x2);
    led_set(LED_HEARTBEAT, false);
    led_set(LED_COMMAND, false);

    /* USART1 TX PA9: alternate function push-pull, 50 MHz. RX PA10: pull-up. */
    gpio_config_pin(GPIOA, 9, 0xB);
    gpio_config_pin(GPIOA, 10, 0x8);
    GPIOA->BSRR = 1UL << 10;

    /* KEY0 PC5: input pull-up. WK_UP PA0: input pull-down. */
    gpio_config_pin(GPIOC, 5, 0x8);
    GPIOC->BSRR = 1UL << 5;
    gpio_config_pin(GPIOA, 0, 0x8);
    GPIOA->BRR = 1UL << 0;
}

static void uart1_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
    USART1->CR1 = 0;
    USART1->CR2 = 0;
    USART1->CR3 = 0;
    USART1->BRR = 625; /* 72 MHz / 115200 = 625. */
    USART1->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
}

void board_init(void)
{
    clock_init();
    gpio_init();
    uart1_init();

    SYSTICK->LOAD = (SYSCLK_HZ / 1000UL) - 1UL;
    SYSTICK->VAL = 0;
    SYSTICK->CTRL = SYSTICK_CTRL_CLKSOURCE | SYSTICK_CTRL_TICKINT | SYSTICK_CTRL_ENABLE;
}

void led_set(LedId led, bool on)
{
    bool high = on;
#if LED_ACTIVE_LOW
    high = !on;
#endif
    if (led == LED_HEARTBEAT) {
        gpio_write(GPIOA, 8, high);
    } else {
        gpio_write(GPIOD, 2, high);
    }
}

void led_toggle(LedId led)
{
    if (led == LED_HEARTBEAT) {
        bool high = (GPIOA->ODR & (1UL << 8)) == 0;
        gpio_write(GPIOA, 8, high);
    } else {
        bool high = (GPIOD->ODR & (1UL << 2)) == 0;
        gpio_write(GPIOD, 2, high);
    }
}

bool button_mode_pressed(void)
{
    bool key0 = !gpio_read(GPIOC, 5);
    bool wkup = gpio_read(GPIOA, 0);
    return key0 || wkup;
}

void uart1_write_byte(uint8_t b)
{
    while ((USART1->SR & USART_SR_TXE) == 0) {
    }
    USART1->DR = b;
}

void uart1_write(const uint8_t *data, uint32_t len)
{
    for (uint32_t i = 0; i < len; i++) {
        uart1_write_byte(data[i]);
    }
    while ((USART1->SR & USART_SR_TC) == 0) {
    }
}

int uart1_read_byte(uint8_t *out)
{
    if ((USART1->SR & USART_SR_RXNE) == 0) {
        return 0;
    }
    *out = (uint8_t)(USART1->DR & 0xFFU);
    return 1;
}
