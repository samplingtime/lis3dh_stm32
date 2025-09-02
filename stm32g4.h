/*
 * stm32g4.h
 *
 *  Created on: Sep 2, 2025
 *      Author: victus
 */

#ifndef INC_STM32G4_H_
#define INC_STM32G4_H_

#include <stdint.h>

#define __vo volatile
#define __weak __attribute__((weak))

/* ================= Processor specific details ================= */

// NVIC ISERx registers
#define NVIC_ISER0                 ((__vo uint32_t*)0xE000E100)
#define NVIC_ISER1                 ((__vo uint32_t*)0xE000E104)
#define NVIC_ISER2                 ((__vo uint32_t*)0xE000E108)
#define NVIC_ISER3                 ((__vo uint32_t*)0xE000E10C)

// NVIC ICERx registers
#define NVIC_ICER0                 ((__vo uint32_t*)0xE000E180)
#define NVIC_ICER1                 ((__vo uint32_t*)0xE000E184)
#define NVIC_ICER2                 ((__vo uint32_t*)0xE000E188)
#define NVIC_ICER3                 ((__vo uint32_t*)0xE000E18C)

// Priority Register Base Address
#define NVIC_PR_BASE_ADDR          ((__vo uint32_t*)0xE000E400)
#define NO_PR_BITS_IMPLEMENTED     4

/* ================== Memory base addresses ================== */
#define FLASH_BASEADDR             0x08000000U
#define SRAM1_BASEADDR             0x20000000U
#define ROM_BASEADDR               0x1FFF0000U
#define SRAM                       SRAM1_BASEADDR

/* ================== Peripheral base addresses ================== */
#define PERIPH_BASE                0x40000000U
#define APB1PERIPH_BASE            PERIPH_BASE
#define APB2PERIPH_BASE            0x40010000U
#define AHB1PERIPH_BASE            0x40020000U
#define AHB2PERIPH_BASE            0x48000000U

/* AHB2: GPIO */
#define GPIOA_BASEADDR             (AHB2PERIPH_BASE + 0x0000)
#define GPIOB_BASEADDR             (AHB2PERIPH_BASE + 0x0400)
#define GPIOC_BASEADDR             (AHB2PERIPH_BASE + 0x0800)
#define GPIOD_BASEADDR             (AHB2PERIPH_BASE + 0x0C00)
#define GPIOE_BASEADDR             (AHB2PERIPH_BASE + 0x1000)
#define GPIOF_BASEADDR             (AHB2PERIPH_BASE + 0x1400)

/* AHB1: RCC */
#define RCC_BASEADDR               (AHB1PERIPH_BASE + 0x1000)

/* APB1: I2C, SPI, USART */
#define I2C1_BASEADDR              (APB1PERIPH_BASE + 0x5400)
#define I2C2_BASEADDR              (APB1PERIPH_BASE + 0x5800)
#define I2C3_BASEADDR              (APB1PERIPH_BASE + 0x5C00)

#define SPI2_BASEADDR              (APB1PERIPH_BASE + 0x3800)
#define SPI3_BASEADDR              (APB1PERIPH_BASE + 0x3C00)
#define USART2_BASEADDR            (APB1PERIPH_BASE + 0x4400)

/* APB2: EXTI, SYSCFG, USART1, SPI1, SPI4 */
#define EXTI_BASEADDR              (APB2PERIPH_BASE + 0x0400)
#define SYSCFG_BASEADDR            (APB2PERIPH_BASE + 0x0000)
#define USART1_BASEADDR            (APB2PERIPH_BASE + 0x3800)
#define SPI1_BASEADDR              (APB2PERIPH_BASE + 0x3000)
#define SPI4_BASEADDR              (APB2PERIPH_BASE + 0x3400)

/************************ Peripheral register definition structures ************************/

typedef struct {
    __vo uint32_t MODER;
    __vo uint32_t OTYPER;
    __vo uint32_t OSPEEDR;
    __vo uint32_t PUPDR;
    __vo uint32_t IDR;
    __vo uint32_t ODR;
    __vo uint32_t BSRR;
    __vo uint32_t LCKR;
    __vo uint32_t AFR[2];
} GPIO_RegDef_t;

typedef struct {
    __vo uint32_t CR;
    __vo uint32_t ICSCR;
    __vo uint32_t CFGR;
    __vo uint32_t PLLCFGR;
    __vo uint32_t PLLSAI1CFGR;
    __vo uint32_t CIER;
    __vo uint32_t CIFR;
    __vo uint32_t CICR;
    __vo uint32_t AHB1RSTR;
    __vo uint32_t AHB2RSTR;
    __vo uint32_t AHB3RSTR;
    uint32_t      RESERVED0;
    __vo uint32_t APB1RSTR1;
    __vo uint32_t APB1RSTR2;
    __vo uint32_t APB2RSTR;
    __vo uint32_t AHB1ENR;
    __vo uint32_t AHB2ENR;
    __vo uint32_t AHB3ENR;
    uint32_t      RESERVED1;
    __vo uint32_t APB1ENR1;
    __vo uint32_t APB1ENR2;
    __vo uint32_t APB2ENR;
} RCC_RegDef_t;

/* G4 EXTI has IMR1, RTSR1, FTSR1, PR1 */
typedef struct {
    __vo uint32_t IMR1;
    __vo uint32_t EMR1;
    __vo uint32_t RTSR1;
    __vo uint32_t FTSR1;
    __vo uint32_t SWIER1;
    __vo uint32_t PR1;
    __vo uint32_t IMR2;
    __vo uint32_t EMR2;
    __vo uint32_t RTSR2;
    __vo uint32_t FTSR2;
    __vo uint32_t SWIER2;
    __vo uint32_t PR2;
} EXTI_RegDef_t;

typedef struct {
    __vo uint32_t MEMRMP;
    __vo uint32_t CFGR1;
    __vo uint32_t EXTICR[4];
    uint32_t RESERVED1[2];
    __vo uint32_t CFGR2;
} SYSCFG_RegDef_t;

typedef struct {
    __vo uint32_t CR1;
    __vo uint32_t CR2;
    __vo uint32_t SR;
    __vo uint32_t DR;
    __vo uint32_t CRCPR;
    __vo uint32_t RXCRCR;
    __vo uint32_t TXCRCR;
    __vo uint32_t I2SCFGR;
    __vo uint32_t I2SPR;
} SPI_RegDef_t;

typedef struct {
    __vo uint32_t CR1;
    __vo uint32_t CR2;
    __vo uint32_t OAR1;
    __vo uint32_t OAR2;
    __vo uint32_t TIMINGR;
    __vo uint32_t TIMEOUTR;
    __vo uint32_t ISR;
    __vo uint32_t ICR;
    __vo uint32_t PECR;
    __vo uint32_t RXDR;
    __vo uint32_t TXDR;
} I2C_RegDef_t;

typedef struct {
    __vo uint32_t CR1;
    __vo uint32_t CR2;
    __vo uint32_t BRR;
    __vo uint32_t GTPR;
    __vo uint32_t RTOR;
    __vo uint32_t RQR;
    __vo uint32_t ISR;
    __vo uint32_t ICR;
    __vo uint32_t RDR;
    __vo uint32_t TDR;
} USART_RegDef_t;

/***************** Peripheral base addresses type casted ******************/
#define GPIOA                   ((GPIO_RegDef_t*) GPIOA_BASEADDR)
#define GPIOB                   ((GPIO_RegDef_t*) GPIOB_BASEADDR)
#define GPIOC                   ((GPIO_RegDef_t*) GPIOC_BASEADDR)
#define GPIOD                   ((GPIO_RegDef_t*) GPIOD_BASEADDR)
#define GPIOE                   ((GPIO_RegDef_t*) GPIOE_BASEADDR)
#define GPIOF                   ((GPIO_RegDef_t*) GPIOF_BASEADDR)

#define RCC                     ((RCC_RegDef_t*) RCC_BASEADDR)
#define EXTI                    ((EXTI_RegDef_t*) EXTI_BASEADDR)
#define SYSCFG                  ((SYSCFG_RegDef_t*) SYSCFG_BASEADDR)

#define SPI1                    ((SPI_RegDef_t*) SPI1_BASEADDR)
#define SPI2                    ((SPI_RegDef_t*) SPI2_BASEADDR)
#define SPI3                    ((SPI_RegDef_t*) SPI3_BASEADDR)
#define SPI4                    ((SPI_RegDef_t*) SPI4_BASEADDR)

#define I2C1                    ((I2C_RegDef_t*) I2C1_BASEADDR)
#define I2C2                    ((I2C_RegDef_t*) I2C2_BASEADDR)
#define I2C3                    ((I2C_RegDef_t*) I2C3_BASEADDR)

#define USART1                  ((USART_RegDef_t*) USART1_BASEADDR)
#define USART2                  ((USART_RegDef_t*) USART2_BASEADDR)

/* ================= Generic macros ================= */
#define ENABLE      1
#define DISABLE     0
#define SET         ENABLE
#define RESET       DISABLE

#define GPIO_PIN_SET    1
#define GPIO_PIN_RESET  0

#define FLAG_SET        1
#define FLAG_RESET      0

/* ================= GPIO clock enable/disable macros ================= */
#define GPIOA_PCLK_EN()     (RCC->AHB2ENR |= (1 << 0))
#define GPIOB_PCLK_EN()     (RCC->AHB2ENR |= (1 << 1))
#define GPIOC_PCLK_EN()     (RCC->AHB2ENR |= (1 << 2))
#define GPIOD_PCLK_EN()     (RCC->AHB2ENR |= (1 << 3))
#define GPIOE_PCLK_EN()     (RCC->AHB2ENR |= (1 << 4))
#define GPIOF_PCLK_EN()     (RCC->AHB2ENR |= (1 << 5))

#define GPIOA_PCLK_DI()     (RCC->AHB2ENR &= ~(1 << 0))
#define GPIOB_PCLK_DI()     (RCC->AHB2ENR &= ~(1 << 1))
#define GPIOC_PCLK_DI()     (RCC->AHB2ENR &= ~(1 << 2))
#define GPIOD_PCLK_DI()     (RCC->AHB2ENR &= ~(1 << 3))
#define GPIOE_PCLK_DI()     (RCC->AHB2ENR &= ~(1 << 4))
#define GPIOF_PCLK_DI()     (RCC->AHB2ENR &= ~(1 << 5))

#define GPIOA_REG_RESET()   do{ RCC->AHB2RSTR |= (1 << 0); RCC->AHB2RSTR &= ~(1 << 0);}while(0)
#define GPIOB_REG_RESET()   do{ RCC->AHB2RSTR |= (1 << 1); RCC->AHB2RSTR &= ~(1 << 1);}while(0)
#define GPIOC_REG_RESET()   do{ RCC->AHB2RSTR |= (1 << 2); RCC->AHB2RSTR &= ~(1 << 2);}while(0)
#define GPIOD_REG_RESET()   do{ RCC->AHB2RSTR |= (1 << 3); RCC->AHB2RSTR &= ~(1 << 3);}while(0)
#define GPIOE_REG_RESET()   do{ RCC->AHB2RSTR |= (1 << 4); RCC->AHB2RSTR &= ~(1 << 4);}while(0)
#define GPIOF_REG_RESET()   do{ RCC->AHB2RSTR |= (1 << 5); RCC->AHB2RSTR &= ~(1 << 5);}while(0)


/* Convert GPIO base address to code (used in SYSCFG->EXTICR) */
#define GPIO_BASEADDR_TO_CODE(x)  ( (x) == GPIOA ? 0U : \
                                    (x) == GPIOB ? 1U : \
                                    (x) == GPIOC ? 2U : \
                                    (x) == GPIOD ? 3U : \
                                    (x) == GPIOE ? 4U : \
                                    (x) == GPIOF ? 5U : 0U )

/* SYSCFG peripheral clock enable (APB2ENR bit for SYSCFG usually bit 0) */
#ifndef SYSCFG_PCLK_EN
#define SYSCFG_PCLK_EN()   ( RCC->APB2ENR |= (1U << 0) )
#endif



#endif /* INC_STM32G4_H_ */
