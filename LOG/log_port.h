#ifndef LOG_PORT_H_
#define LOG_PORT_H_


#include <stdint.h>

#include "../LOG/log_reset.h"

void 	 LogPort_Init(void);
int      LogPort_IsTxReady(void);
void     LogPort_TxByte(uint8_t b);
uint32_t LogPort_CriticalEnter(void);
void     LogPort_CriticalExit(uint32_t state);
void 	 LogPort_SystemReset(void) __attribute__((noreturn));
void 	 LogPort_SleepMode(void);

/* Extract the reset cause - Device Specific */
LogResetCause_t LogPort_GetResetCause(uint32_t *raw);


#endif /* LOG_PORT_H_ */
