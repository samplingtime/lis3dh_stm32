/*
 * stm32g4_i2c_driver.h
 *
 *  Created on: Sep 2, 2025
 *      Author: victus
 */

#ifndef INC_STM32G4_I2C_DRIVER_H_
#define INC_STM32G4_I2C_DRIVER_H_

#include "stm32g4.h"

/******** Configuration structure for I2C peripheral *********/

typedef struct {
	uint32_t I2C_SCLSpeed;       /* Desired I2C clock speed in Hz */
	uint32_t I2C_DeviceAddress;  /* Own device address (7-bit or 10-bit) */
	uint8_t  I2C_AutoEnd;        /* Enable/disable automatic STOP after NBYTES transfer */
	uint8_t  I2C_AddrMode;       /* 0 = 7-bit, 1 = 10-bit addressing */
	uint32_t I2C_Timing;
} I2C_Config_t;

/******** Handle structure for I2C peripheral *********/

typedef struct {
	I2C_RegDef_t *pI2Cx;       /* Pointer to I2C registers */
	I2C_Config_t I2C_Config;   /* I2C configuration settings */
} I2C_Handle_t;

/******** I2C speed modes ********/
#define I2C_SCL_SPEED_SM		100000U    /* Standard Mode (100 kHz) */
#define I2C_SCL_SPEED_FM		400000U    /* Fast Mode (400 kHz) */
#define I2C_SCL_SPEED_FMP		1000000U   /* Fast Mode Plus (1 MHz) */

/******** Addressing mode ********/
#define I2C_ADDRMODE_7BIT        0
#define I2C_ADDRMODE_10BIT       1

/******** AutoEnd mode ********/
#define I2C_AUTOEND_DISABLE      0
#define I2C_AUTOEND_ENABLE       1


/*******************  Bit definition for I2C_CR1 register  *******************/
#define I2C_CR1_PE              0U   /* Peripheral enable */
#define I2C_CR1_TXIE            1U   /* TX interrupt enable */
#define I2C_CR1_RXIE            2U   /* RX interrupt enable */
#define I2C_CR1_NACKIE          4U
#define I2C_CR1_STOPIE          5U
#define I2C_CR1_TCIE            6U
#define I2C_CR1_ERRIE           7U
#define I2C_CR1_DNF             8U
#define I2C_CR1_ANFOFF          12U
#define I2C_CR1_DD              14U
#define I2C_CR1_SBC             16U
#define I2C_CR1_NOSTRETCH       17U
#define I2C_CR1_GCEN            19U
#define I2C_CR1_SMBHEN          20U
#define I2C_CR1_SMBDEN          21U
#define I2C_CR1_ALERTEN         22U
#define I2C_CR1_PECEN           23U

/*******************  Bit definition for I2C_CR2 register  *******************/
#define I2C_CR2_SADD            0U
#define I2C_CR2_RD_WRN          10U
#define I2C_CR2_ADD10           11U
#define I2C_CR2_HEAD10R         12U
#define I2C_CR2_START           13U
#define I2C_CR2_STOP            14U
#define I2C_CR2_NACK            15U
#define I2C_CR2_NBYTES          16U
#define I2C_CR2_RELOAD          24U
#define I2C_CR2_AUTOEND         25U
#define I2C_CR2_PECBYTE         26U

/*******************  Bit definition for I2C_ISR register  *******************/
#define I2C_ISR_TXE             0U
#define I2C_ISR_TXIS            1U
#define I2C_ISR_RXNE            2U
#define I2C_ISR_ADDR            3U
#define I2C_ISR_NACKF           4U
#define I2C_ISR_STOPF           5U
#define I2C_ISR_TC              6U
#define I2C_ISR_TCR             7U
#define I2C_ISR_BERR            8U
#define I2C_ISR_ARLO            9U
#define I2C_ISR_OVR             10U
#define I2C_ISR_PECERR          11U
#define I2C_ISR_TIMEOUT         12U
#define I2C_ISR_ALERT           13U
#define I2C_ISR_BUSY            15U

/*******************  Bit definition for I2C_ICR register  *******************/
#define I2C_ICR_ADDRCF          3U
#define I2C_ICR_NACKCF          4U
#define I2C_ICR_STOPCF          5U
#define I2C_ICR_BERRCF          8U
#define I2C_ICR_ARLOCF          9U
#define I2C_ICR_OVRCF           10U
#define I2C_ICR_TIMEOUTCF       12U
#define I2C_ICR_ALERTCF         13U



/******** I2C status flag definitions (ISR register) ********/
#define I2C_FLAG_TXE             (1 << I2C_ISR_TXE)      /* Transmit data register empty */
#define I2C_FLAG_TXIS            (1 << I2C_ISR_TXIS)     /* Transmit interrupt status */
#define I2C_FLAG_RXNE            (1 << I2C_ISR_RXNE)     /* Receive data register not empty */
#define I2C_FLAG_ADDR            (1 << I2C_ISR_ADDR)     /* Address matched */
#define I2C_FLAG_NACKF           (1 << I2C_ISR_NACKF)    /* NACK received flag */
#define I2C_FLAG_STOPF           (1 << I2C_ISR_STOPF)    /* Stop detection flag */
#define I2C_FLAG_TC              (1 << I2C_ISR_TC)       /* Transfer complete */
#define I2C_FLAG_TCR             (1 << I2C_ISR_TCR)      /* Transfer complete reload */
#define I2C_FLAG_BERR            (1 << I2C_ISR_BERR)     /* Bus error */
#define I2C_FLAG_ARLO            (1 << I2C_ISR_ARLO)     /* Arbitration lost */
#define I2C_FLAG_OVR             (1 << I2C_ISR_OVR)      /* Overrun/Underrun */
#define I2C_FLAG_TIMEOUT         (1 << I2C_ISR_TIMEOUT)  /* Timeout flag */
#define I2C_FLAG_ALERT           (1 << I2C_ISR_ALERT)    /* SMBus alert */
#define I2C_FLAG_BUSY            (1 << I2C_ISR_BUSY)     /* Bus busy */
#define I2C_FLAG_DIR             (1 << I2C_ISR_DIR)      /* Transfer direction (0=Write, 1=Read) */

/******** I2C clock control macros ********/
#define I2C1_PCLK_EN()    (RCC->APB1ENR1 |= (1 << 21))
#define I2C2_PCLK_EN()    (RCC->APB1ENR1 |= (1 << 22))
#define I2C3_PCLK_EN()    (RCC->APB1ENR1 |= (1 << 23))

#define I2C1_PCLK_DI()    (RCC->APB1ENR1 &= ~(1 << 21))
#define I2C2_PCLK_DI()    (RCC->APB1ENR1 &= ~(1 << 22))
#define I2C3_PCLK_DI()    (RCC->APB1ENR1 &= ~(1 << 23))

#define I2C1_REG_RESET()  do { (RCC->APB1RSTR1 |= (1 << 21)); (RCC->APB1RSTR1 &= ~(1 << 21)); } while(0)
#define I2C2_REG_RESET()  do { (RCC->APB1RSTR1 |= (1 << 22)); (RCC->APB1RSTR1 &= ~(1 << 22)); } while(0)
#define I2C3_REG_RESET()  do { (RCC->APB1RSTR1 |= (1 << 23)); (RCC->APB1RSTR1 &= ~(1 << 23)); } while(0)

/* Peripheral Clock setup */
void I2C_PeriClockCtrl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi);

/* Init and De-init */
void I2C_Init(I2C_Handle_t *pI2CHandle);
void I2C_DeInit(I2C_RegDef_t *pI2Cx);

/* Data send and Receive */
void I2C_MasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer,
		                uint32_t Len, uint8_t SlaveAddr, uint8_t repeatedStart);

void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer,
		                   uint32_t Len, uint8_t SlaveAddr, uint8_t repeatedStart);

/* IRQ Configuration and ISR handling */
void I2C_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void I2C_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);

/* Other peripheral control APIs */
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi);
uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagName);
void I2C_ClearFlag(I2C_RegDef_t *pI2Cx, uint32_t FlagName);

#endif /* INC_STM32G4_I2C_DRIVER_H_ */
