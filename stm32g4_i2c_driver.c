/*
 * stm32g4_i2c_driver.c
 *
 *  Created on: Sep 2, 2025
 *      Author: victus (corrected)
 *
 *  Implements I2C v2 (STM32G4):
 *   - TIMINGR, CR2 transfer engine, ISR/ICR, RXDR/TXDR.
 *   - Blocking/polling master send/receive.
 */

#include "stm32g4_i2c_driver.h"

/* --- Helpers for RCC PCLK retrieval (user must implement) --- */
extern uint32_t RCC_GetPCLK1Value(void);

/* Peripheral Clock setup */
void I2C_PeriClockCtrl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
    if (EnorDi) {
        if (pI2Cx == I2C1) {
            RCC->APB1ENR1 |= (1 << 21);
        } else if (pI2Cx == I2C2) {
            RCC->APB1ENR1 |= (1 << 22);
        } else if (pI2Cx == I2C3) {
            RCC->APB1ENR1 |= (1 << 23);
        }
    } else {
        if (pI2Cx == I2C1) {
            RCC->APB1ENR1 &= ~(1 << 21);
        } else if (pI2Cx == I2C2) {
            RCC->APB1ENR1 &= ~(1 << 22);
        } else if (pI2Cx == I2C3) {
            RCC->APB1ENR1 &= ~(1 << 23);
        }
    }
}

/* Peripheral enable/disable */
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
    if (EnorDi) {
        pI2Cx->CR1 |= (1U << I2C_CR1_PE);
    } else {
        pI2Cx->CR1 &= ~(1U << I2C_CR1_PE);
    }
}

/* Get flag status */
uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagName)
{
    return (pI2Cx->ISR & FlagName) ? FLAG_SET : FLAG_RESET;
}

/* Clear flags (via ICR) */
void I2C_ClearFlag(I2C_RegDef_t *pI2Cx, uint32_t FlagName)
{
    uint32_t icr = 0;

    if (FlagName & I2C_FLAG_ADDR)    icr |= (1U << I2C_ICR_ADDRCF);
    if (FlagName & I2C_FLAG_NACKF)   icr |= (1U << I2C_ICR_NACKCF);
    if (FlagName & I2C_FLAG_STOPF)   icr |= (1U << I2C_ICR_STOPCF);
    if (FlagName & I2C_FLAG_BERR)    icr |= (1U << I2C_ICR_BERRCF);
    if (FlagName & I2C_FLAG_ARLO)    icr |= (1U << I2C_ICR_ARLOCF);
    if (FlagName & I2C_FLAG_OVR)     icr |= (1U << I2C_ICR_OVRCF);
    if (FlagName & I2C_FLAG_TIMEOUT) icr |= (1U << I2C_ICR_TIMEOUTCF);
    if (FlagName & I2C_FLAG_ALERT)   icr |= (1U << I2C_ICR_ALERTCF);

    if (icr) {
        pI2Cx->ICR = icr;
    }
}

/* Init I2C peripheral */
void I2C_Init(I2C_Handle_t *pI2CHandle)
{
    /* Enable clock */
    I2C_PeriClockCtrl(pI2CHandle->pI2Cx, ENABLE);

    /* Disable peripheral */
    I2C_PeripheralControl(pI2CHandle->pI2Cx, DISABLE);

    /* Configure timing (user must supply valid TIMINGR) */
    pI2CHandle->pI2Cx->TIMINGR = pI2CHandle->I2C_Config.I2C_Timing;

    /* Configure own address if needed */
    if (pI2CHandle->I2C_Config.I2C_DeviceAddress) {
        uint32_t oar1 = (pI2CHandle->I2C_Config.I2C_DeviceAddress & 0x7F) << 1;
        oar1 |= (1U << 14); /* OA1EN */
        pI2CHandle->pI2Cx->OAR1 = oar1;
    }

    /* Enable peripheral */
    I2C_PeripheralControl(pI2CHandle->pI2Cx, ENABLE);
}

/* Reset peripheral */
void I2C_DeInit(I2C_RegDef_t *pI2Cx)
{
    if (pI2Cx == I2C1) {
        RCC->APB1RSTR1 |= (1U << 21);
        RCC->APB1RSTR1 &= ~(1U << 21);
    } else if (pI2Cx == I2C2) {
        RCC->APB1RSTR1 |= (1U << 22);
        RCC->APB1RSTR1 &= ~(1U << 22);
    } else if (pI2Cx == I2C3) {
        RCC->APB1RSTR1 |= (1U << 23);
        RCC->APB1RSTR1 &= ~(1U << 23);
    }
}

/* --- Internal helpers --- */
static void I2C_MasterStartAndAddr(I2C_RegDef_t *pI2Cx, uint16_t SlaveAddr7b,
                                   uint8_t read, uint32_t len, uint8_t autoend)
{
    uint32_t cr2 = 0;

    cr2 |= ((SlaveAddr7b & 0x7FU) << 1);          /* SADD */
    if (read) cr2 |= (1U << I2C_CR2_RD_WRN);
    cr2 |= (len << I2C_CR2_NBYTES);
    if (autoend) cr2 |= (1U << I2C_CR2_AUTOEND);

    pI2Cx->CR2 = cr2;
    pI2Cx->CR2 |= (1U << I2C_CR2_START);
}

static void I2C_GenerateSTOP(I2C_RegDef_t *pI2Cx)
{
    pI2Cx->CR2 |= (1U << I2C_CR2_STOP);
}

/* Blocking Master Transmit */
void I2C_MasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer,
                        uint32_t Len, uint8_t SlaveAddr, uint8_t repeatedStart)
{
    uint8_t autoend = (repeatedStart == 0) ? 1 : 0;

    while (I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_BUSY));

    I2C_MasterStartAndAddr(pI2CHandle->pI2Cx, SlaveAddr, 0, Len, autoend);

    while (Len--) {
        while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TXIS));
        pI2CHandle->pI2Cx->TXDR = *pTxBuffer++;
    }

    if (autoend) {
        while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_STOPF));
        I2C_ClearFlag(pI2CHandle->pI2Cx, I2C_FLAG_STOPF);
    } else {
        while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TC));
        I2C_GenerateSTOP(pI2CHandle->pI2Cx);
        while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_STOPF));
        I2C_ClearFlag(pI2CHandle->pI2Cx, I2C_FLAG_STOPF);
    }
}

/* Blocking Master Receive */
void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer,
                           uint32_t Len, uint8_t SlaveAddr, uint8_t repeatedStart)
{
    uint8_t autoend = (repeatedStart == 0) ? 1 : 0;

    while (I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_BUSY));

    I2C_MasterStartAndAddr(pI2CHandle->pI2Cx, SlaveAddr, 1, Len, autoend);

    while (Len--) {
        while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_RXNE));
        *pRxBuffer++ = (uint8_t)pI2CHandle->pI2Cx->RXDR;
    }

    if (autoend) {
        while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_STOPF));
        I2C_ClearFlag(pI2CHandle->pI2Cx, I2C_FLAG_STOPF);
    } else {
        while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TC));
        I2C_GenerateSTOP(pI2CHandle->pI2Cx);
        while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_STOPF));
        I2C_ClearFlag(pI2CHandle->pI2Cx, I2C_FLAG_STOPF);
    }
}

/* IRQ config */
void I2C_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
{
    uint8_t iser_index = IRQNumber / 32U;
    uint8_t iser_bit   = IRQNumber % 32U;

    if (EnorDi) {
        *((volatile uint32_t *)(NVIC_ISER0 + (iser_index * 4U))) = (1U << iser_bit);
    } else {
        *((volatile uint32_t *)(NVIC_ICER0 + (iser_index * 4U))) = (1U << iser_bit);
    }
}

void I2C_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
    uint8_t iprx = IRQNumber / 4U;
    uint8_t section = IRQNumber % 4U;
    uint32_t shift = (8U * section) + (8U - NO_PR_BITS_IMPLEMENTED);

    volatile uint32_t *ipr = (uint32_t *)NVIC_PR_BASE_ADDR;
    ipr[iprx] |= (IRQPriority << shift);
}
