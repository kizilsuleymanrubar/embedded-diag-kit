#include <stddef.h>
#include "stm32f4xx.h"

#include "../LOG/log_port.h"


#define UART_BAUDRATE 		115200
#define SYS_FREQ 			16000000
#define APB1_CLK 			SYS_FREQ
#define UART_TX_AF			7U


static inline void uart_set_baudrate(uint32_t periph_clk, uint32_t baudrate)
{
	USART2->BRR = ((periph_clk + (baudrate / 2U)) / baudrate);
}


void LogPort_Init(void)
{
	NVIC_SetPriorityGrouping(3);
	(void)SysTick_Config(SYS_FREQ / 1000U);

	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
	RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
	(void)RCC->AHB1ENR;
	(void)RCC->APB1ENR;

	GPIOA->MODER = (GPIOA->MODER & ~GPIO_MODER_MODER2_Msk) | GPIO_MODER_MODER2_1;
	GPIOA->AFR[0] = (GPIOA->AFR[0] & ~GPIO_AFRL_AFSEL2_Msk) | (UART_TX_AF << GPIO_AFRL_AFSEL2_Pos);

	uart_set_baudrate(APB1_CLK, UART_BAUDRATE);
	USART2->CR1 = (USART_CR1_UE | USART_CR1_TE);
}


int LogPort_IsTxReady(void)
{
    return (USART2->SR & USART_SR_TXE) != 0U;
}


void LogPort_TxByte(uint8_t b)
{
    USART2->DR = b;
}


uint32_t LogPort_CriticalEnter(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}


void LogPort_CriticalExit(uint32_t state)
{
    __set_PRIMASK(state);
}


void LogPort_SystemReset(void)
{
	while (!(USART2->SR & USART_SR_TC));
	NVIC_SystemReset();
}


void LogPort_SleepMode(void)
{
	while (!(USART2->SR & USART_SR_TC));

	SysTick->CTRL = 0;
	SysTick->VAL = 0;
	SCB->ICSR = SCB_ICSR_PENDSTCLR_Msk;
	SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;
	__enable_irq();
	__WFI();
}


LogResetCause_t LogPort_GetResetCause(uint32_t *raw)
{
    uint32_t csr = RCC->CSR;
    LogResetCause_t cause;

    if (raw != NULL) *raw = csr;

    if      (csr & RCC_CSR_IWDGRSTF) cause = LOG_RESET_WDG;
    else if (csr & RCC_CSR_WWDGRSTF) cause = LOG_RESET_WWDG;
    else if (csr & RCC_CSR_LPWRRSTF) cause = LOG_RESET_LOW_POWER;
    else if (csr & RCC_CSR_SFTRSTF)  cause = LOG_RESET_SOFTWARE;
    else if (csr & RCC_CSR_PORRSTF)  cause = LOG_RESET_POWER_ON;   /* POR also sets BORRSTF */
    else if (csr & RCC_CSR_BORRSTF)  cause = LOG_RESET_BROWN_OUT;
    else if (csr & RCC_CSR_PINRSTF)  cause = LOG_RESET_PIN;        /* set along with every other reset */
    else                             cause = LOG_RESET_UNKNOWN;

    RCC->CSR |= RCC_CSR_RMVF;
    return cause;
}
