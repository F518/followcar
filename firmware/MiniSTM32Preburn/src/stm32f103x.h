#ifndef STM32F103X_H
#define STM32F103X_H

#include <stdint.h>

#define __IO volatile

typedef struct {
    __IO uint32_t CR;
    __IO uint32_t CFGR;
    __IO uint32_t CIR;
    __IO uint32_t APB2RSTR;
    __IO uint32_t APB1RSTR;
    __IO uint32_t AHBENR;
    __IO uint32_t APB2ENR;
    __IO uint32_t APB1ENR;
    __IO uint32_t BDCR;
    __IO uint32_t CSR;
} RCC_TypeDef;

typedef struct {
    __IO uint32_t CRL;
    __IO uint32_t CRH;
    __IO uint32_t IDR;
    __IO uint32_t ODR;
    __IO uint32_t BSRR;
    __IO uint32_t BRR;
    __IO uint32_t LCKR;
} GPIO_TypeDef;

typedef struct {
    __IO uint32_t SR;
    __IO uint32_t DR;
    __IO uint32_t BRR;
    __IO uint32_t CR1;
    __IO uint32_t CR2;
    __IO uint32_t CR3;
    __IO uint32_t GTPR;
} USART_TypeDef;

typedef struct {
    __IO uint32_t CTRL;
    __IO uint32_t LOAD;
    __IO uint32_t VAL;
    __IO uint32_t CALIB;
} SysTick_TypeDef;

typedef struct {
    __IO uint32_t ACR;
    __IO uint32_t KEYR;
    __IO uint32_t OPTKEYR;
    __IO uint32_t SR;
    __IO uint32_t CR;
    __IO uint32_t AR;
    __IO uint32_t RESERVED;
    __IO uint32_t OBR;
    __IO uint32_t WRPR;
} FLASH_TypeDef;

typedef struct {
    __IO uint32_t SR;
    __IO uint32_t CR1;
    __IO uint32_t CR2;
    __IO uint32_t SMPR1;
    __IO uint32_t SMPR2;
    __IO uint32_t JOFR1;
    __IO uint32_t JOFR2;
    __IO uint32_t JOFR3;
    __IO uint32_t JOFR4;
    __IO uint32_t HTR;
    __IO uint32_t LTR;
    __IO uint32_t SQR1;
    __IO uint32_t SQR2;
    __IO uint32_t SQR3;
    __IO uint32_t JSQR;
    __IO uint32_t JDR1;
    __IO uint32_t JDR2;
    __IO uint32_t JDR3;
    __IO uint32_t JDR4;
    __IO uint32_t DR;
} ADC_TypeDef;

#define PERIPH_BASE       0x40000000UL
#define APB1PERIPH_BASE   PERIPH_BASE
#define APB2PERIPH_BASE   (PERIPH_BASE + 0x10000UL)
#define AHBPERIPH_BASE    (PERIPH_BASE + 0x20000UL)

#define GPIOA_BASE        (APB2PERIPH_BASE + 0x0800UL)
#define GPIOB_BASE        (APB2PERIPH_BASE + 0x0C00UL)
#define GPIOC_BASE        (APB2PERIPH_BASE + 0x1000UL)
#define GPIOD_BASE        (APB2PERIPH_BASE + 0x1400UL)
#define RCC_BASE          (AHBPERIPH_BASE + 0x1000UL)
#define FLASH_BASE        (AHBPERIPH_BASE + 0x2000UL)
#define USART1_BASE       (APB2PERIPH_BASE + 0x3800UL)
#define ADC1_BASE         (APB2PERIPH_BASE + 0x2400UL)
#define TIM2_BASE         (APB1PERIPH_BASE + 0x0000UL)
#define TIM3_BASE         (APB1PERIPH_BASE + 0x0400UL)

#define RCC               ((RCC_TypeDef *)RCC_BASE)
#define FLASH             ((FLASH_TypeDef *)FLASH_BASE)
#define GPIOA             ((GPIO_TypeDef *)GPIOA_BASE)
#define GPIOB             ((GPIO_TypeDef *)GPIOB_BASE)
#define GPIOC             ((GPIO_TypeDef *)GPIOC_BASE)
#define GPIOD             ((GPIO_TypeDef *)GPIOD_BASE)
#define USART1            ((USART_TypeDef *)USART1_BASE)
#define ADC1              ((ADC_TypeDef *)ADC1_BASE)
#define TIM2              ((TIM_TypeDef *)TIM2_BASE)
#define TIM3              ((TIM_TypeDef *)TIM3_BASE)
#define SYSTICK           ((SysTick_TypeDef *)0xE000E010UL)

#define RCC_CR_HSEON      (1UL << 16)
#define RCC_CR_HSERDY     (1UL << 17)
#define RCC_CR_PLLON      (1UL << 24)
#define RCC_CR_PLLRDY     (1UL << 25)

#define RCC_CFGR_SW_PLL   (2UL << 0)
#define RCC_CFGR_SWS_PLL  (2UL << 2)
#define RCC_CFGR_HPRE_DIV1 (0UL << 4)
#define RCC_CFGR_PPRE1_DIV2 (4UL << 8)
#define RCC_CFGR_PPRE2_DIV1 (0UL << 11)
#define RCC_CFGR_ADCPRE_DIV6 (2UL << 14)
#define RCC_CFGR_PLLSRC_HSE (1UL << 16)
#define RCC_CFGR_PLLMULL9 (7UL << 18)

#define RCC_APB2ENR_AFIOEN  (1UL << 0)
#define RCC_APB2ENR_IOPAEN  (1UL << 2)
#define RCC_APB2ENR_IOPBEN  (1UL << 3)
#define RCC_APB2ENR_IOPCEN  (1UL << 4)
#define RCC_APB2ENR_IOPDEN  (1UL << 5)
#define RCC_APB2ENR_ADC1EN  (1UL << 9)
#define RCC_APB2ENR_USART1EN (1UL << 14)

#define RCC_APB1ENR_TIM2EN  (1UL << 0)
#define RCC_APB1ENR_TIM3EN  (1UL << 1)

#define USART_SR_RXNE     (1UL << 5)
#define USART_SR_TC       (1UL << 6)
#define USART_SR_TXE      (1UL << 7)
#define USART_CR1_RE      (1UL << 2)
#define USART_CR1_TE      (1UL << 3)
#define USART_CR1_UE      (1UL << 13)

#define SYSTICK_CTRL_ENABLE    (1UL << 0)
#define SYSTICK_CTRL_TICKINT   (1UL << 1)
#define SYSTICK_CTRL_CLKSOURCE (1UL << 2)

#define FLASH_ACR_LATENCY_2 (2UL << 0)
#define FLASH_ACR_PRFTBE    (1UL << 4)

#define ADC_SR_EOC        (1UL << 1)
#define ADC_CR2_ADON      (1UL << 0)
#define ADC_CR2_CAL       (1UL << 2)
#define ADC_CR2_RSTCAL    (1UL << 3)
#define ADC_CR2_EXTSEL_SWSTART (7UL << 17)
#define ADC_CR2_EXTTRIG   (1UL << 20)
#define ADC_CR2_SWSTART   (1UL << 22)

typedef struct {
    __IO uint32_t CR1;
    __IO uint32_t CR2;
    __IO uint32_t SMCR;
    __IO uint32_t DIER;
    __IO uint32_t SR;
    __IO uint32_t EGR;
    __IO uint32_t CCMR1;
    __IO uint32_t CCMR2;
    __IO uint32_t CCER;
    __IO uint32_t CNT;
    __IO uint32_t PSC;
    __IO uint32_t ARR;
    __IO uint32_t RESERVED0;
    __IO uint32_t CCR1;
    __IO uint32_t CCR2;
    __IO uint32_t CCR3;
    __IO uint32_t CCR4;
    __IO uint32_t RESERVED1;
    __IO uint32_t DCR;
    __IO uint32_t DMAR;
} TIM_TypeDef;

#define TIM_CR1_CEN       (1UL << 0)
#define TIM_CR1_ARPE      (1UL << 7)
#define TIM_EGR_UG        (1UL << 0)
#define TIM_CCER_CC1E     (1UL << 0)
#define TIM_CCER_CC2E     (1UL << 4)
#define TIM_CCMR1_OC1PE   (1UL << 3)
#define TIM_CCMR1_OC2PE   (1UL << 11)

#endif
