#include "stm32f4xx.h"
#include "wdg.h"


#define IWDG_KEY_RELOAD     0xAAAAU
#define IWDG_KEY_UNLOCK     0x5555U
#define IWDG_KEY_START      0xCCCCU
#define IWDG_PR_32       	(IWDG_PR_PR_1 | IWDG_PR_PR_0)


void WDG_Init(void)
{
#ifdef DEBUG
    DBGMCU->APB1FZ |= DBGMCU_APB1_FZ_DBG_IWDG_STOP;
#endif

    IWDG->KR  = IWDG_KEY_START;
    IWDG->KR  = IWDG_KEY_UNLOCK;
    IWDG->PR  = IWDG_PR_32;
    IWDG->RLR = WDG_TIMEOUT_MS;
    while (IWDG->SR != 0U);
    IWDG->KR  = IWDG_KEY_RELOAD;

}


void WDG_Refresh(void)
{
    IWDG->KR = IWDG_KEY_RELOAD;
}
