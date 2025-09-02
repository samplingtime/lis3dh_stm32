/* stm32g4_gpio_driver.c  (corrected) */

#include "stm32g4_gpio_driver.h"

/* Peripheral Clock setup */
void GPIO_PeriClockCtrl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi)
{
    if (EnorDi == ENABLE)
    {
        if (pGPIOx == GPIOA) GPIOA_PCLK_EN();
        else if (pGPIOx == GPIOB) GPIOB_PCLK_EN();
        else if (pGPIOx == GPIOC) GPIOC_PCLK_EN();
        else if (pGPIOx == GPIOD) GPIOD_PCLK_EN();
        else if (pGPIOx == GPIOE) GPIOE_PCLK_EN();
        else if (pGPIOx == GPIOF) GPIOF_PCLK_EN();
    }
    else
    {
        if (pGPIOx == GPIOA) GPIOA_PCLK_DI();
        else if (pGPIOx == GPIOB) GPIOB_PCLK_DI();
        else if (pGPIOx == GPIOC) GPIOC_PCLK_DI();
        else if (pGPIOx == GPIOD) GPIOD_PCLK_DI();
        else if (pGPIOx == GPIOE) GPIOE_PCLK_DI();
        else if (pGPIOx == GPIOF) GPIOF_PCLK_DI();
    }
}

/* Init and De-init */
void GPIO_Init(GPIO_Handle_t *pGPIOHandle)
{
    uint32_t pin = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber;
    uint32_t mode = pGPIOHandle->GPIO_PinConfig.GPIO_PinMode;
    uint32_t speed = pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed;
    uint32_t pupd = pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl;
    uint32_t otype = pGPIOHandle->GPIO_PinConfig.GPIO_PinOPType;

    /* 1. enable peripheral clock */
    GPIO_PeriClockCtrl(pGPIOHandle->pGPIOx, ENABLE);

    /* 2. Configure MODER (2 bits per pin) */
    pGPIOHandle->pGPIOx->MODER &= ~(0x3U << (2U * pin));
    pGPIOHandle->pGPIOx->MODER |=  ((mode & 0x3U) << (2U * pin));

    /* 3. Configure OTYPER (1 bit per pin) */
    pGPIOHandle->pGPIOx->OTYPER &= ~(1U << pin);
    pGPIOHandle->pGPIOx->OTYPER |=  ((otype & 0x1U) << pin);

    /* 4. Configure OSPEEDR (2 bits per pin) */
    pGPIOHandle->pGPIOx->OSPEEDR &= ~(0x3U << (2U * pin));
    pGPIOHandle->pGPIOx->OSPEEDR |=  ((speed & 0x3U) << (2U * pin));

    /* 5. Configure PUPDR (2 bits per pin) */
    pGPIOHandle->pGPIOx->PUPDR &= ~(0x3U << (2U * pin));
    pGPIOHandle->pGPIOx->PUPDR |=  ((pupd & 0x3U) << (2U * pin));

    /* 6. Configure AF if needed */
    if (mode == GPIO_MODE_ALTFN)
    {
        uint32_t afr_index = pin / 8U;
        uint32_t afr_pos   = (pin % 8U) * 4U;
        pGPIOHandle->pGPIOx->AFR[afr_index] &= ~(0xFU << afr_pos);
        pGPIOHandle->pGPIOx->AFR[afr_index] |= ((pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFncMode & 0xFU) << afr_pos);
    }

    /* 7. Configure EXTI if interrupt mode requested */
    if (mode == GPIO_MODE_IT_FT || mode == GPIO_MODE_IT_RT || mode == GPIO_MODE_IT_RFT)
    {
        /* Select edge trigger */
        if (mode == GPIO_MODE_IT_FT) {
            if (pin < 32) EXTI->FTSR1 |=  (1U << pin);
            else           EXTI->FTSR2 |=  (1U << (pin - 32));
            /* clear RTSR for that line */
            if (pin < 32) EXTI->RTSR1 &=  ~(1U << pin);
            else           EXTI->RTSR2 &=  ~(1U << (pin - 32));
        } else if (mode == GPIO_MODE_IT_RT) {
            if (pin < 32) EXTI->RTSR1 |=  (1U << pin);
            else           EXTI->RTSR2 |=  (1U << (pin - 32));
            if (pin < 32) EXTI->FTSR1 &=  ~(1U << pin);
            else           EXTI->FTSR2 &=  ~(1U << (pin - 32));
        } else { /* both */
            if (pin < 32) EXTI->FTSR1 |=  (1U << pin), EXTI->RTSR1 |=  (1U << pin);
            else           EXTI->FTSR2 |=  (1U << (pin - 32)), EXTI->RTSR2 |=  (1U << (pin - 32));
        }

        /* Configure SYSCFG exticr : port selection */
        uint32_t exticr_index = (pin / 4U);
        uint32_t exticr_pos = (pin % 4U) * 4U;
        uint32_t portcode = GPIO_BASEADDR_TO_CODE(pGPIOHandle->pGPIOx);

        SYSCFG_PCLK_EN();
        SYSCFG->EXTICR[exticr_index] &= ~(0xFU << exticr_pos);
        SYSCFG->EXTICR[exticr_index] |= (portcode << exticr_pos);

        /* Enable corresponding IMR */
        if (pin < 32) EXTI->IMR1 |= (1U << pin);
        else           EXTI->IMR2 |= (1U << (pin - 32));
    }
}

void GPIO_DeInit(GPIO_RegDef_t *pGPIOx)
{
    if (pGPIOx == GPIOA) GPIOA_REG_RESET();
    else if (pGPIOx == GPIOB) GPIOB_REG_RESET();
    else if (pGPIOx == GPIOC) GPIOC_REG_RESET();
    else if (pGPIOx == GPIOD) GPIOD_REG_RESET();
    else if (pGPIOx == GPIOE) GPIOE_REG_RESET();
    else if (pGPIOx == GPIOF) GPIOF_REG_RESET();
}

/* Data read and write */
uint8_t GPIO_ReadInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
    return (uint8_t)((pGPIOx->IDR >> PinNumber) & 0x1U);
}

uint16_t GPIO_ReadInputPort(GPIO_RegDef_t *pGPIOx)
{
    return (uint16_t)(pGPIOx->IDR & 0xFFFFU);
}

void GPIO_WriteOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t Value)
{
    if (Value == GPIO_PIN_SET)
        pGPIOx->BSRR = (1U << PinNumber);      /* use BSRR to set safely */
    else
        pGPIOx->BSRR = (1U << (PinNumber + 16U)); /* reset via upper half */
}

void GPIO_WriteOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value)
{
    pGPIOx->ODR = (uint32_t)Value;
}

void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
    pGPIOx->ODR ^= (1U << PinNumber);
}

/* IRQ Configuration and ISR Handling */
void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
{
    uint32_t iser_index = IRQNumber / 32U;
    uint32_t iser_bit = IRQNumber % 32U;

    if (EnorDi == ENABLE)
        NVIC_ISER0[iser_index] = (1U << iser_bit);
    else
        NVIC_ICER0[iser_index] = (1U << iser_bit);
}

/* Set IRQ priority - safest: treat NVIC IPR as byte-array indexed by IRQNumber */
void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
    volatile uint8_t *ip = (volatile uint8_t *)NVIC_PR_BASE_ADDR;
    uint8_t priority = (uint8_t)(IRQPriority << (8U - NO_PR_BITS_IMPLEMENTED));
    ip[IRQNumber] = priority;
}

void GPIO_IRQHandling(uint8_t PinNumber)
{
    if (PinNumber < 32)
    {
        if (EXTI->PR1 & (1U << PinNumber)) {
            EXTI->PR1 |= (1U << PinNumber); /* clear by writing 1 */
        }
    }
    else
    {
        uint8_t pn = PinNumber - 32U;
        if (EXTI->PR2 & (1U << pn)) {
            EXTI->PR2 |= (1U << pn);
        }
    }
}
