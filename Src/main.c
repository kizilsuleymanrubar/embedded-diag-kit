#include "faults.h"
#include "wdg.h"
#include "../LOG/log.h"


/* ------------------------------ Test scenarios  ----------------------------- */
#define TEST_NONE            0   /* normal run                                  */
#define TEST_SW_WDT          1   /* main stalls > 2sec > Software WDT reset     */
#define TEST_IWDG            2   /* IRQ off, no refresh         -> Watchdog     */
#define TEST_DIV0            3   /* UsageFault->HardFault->halt -> Watchdog     */
#define TEST_BUSFAULT        4   /* BusFault->HardFault->halt   -> Watchdog     */
#define TEST_ASSERT_HALT     5   /* DYNAMIC_ASSERT->halt        -> Watchdog     */
#define TEST_ASSERT_SLEEP    6   /* LOG_ERR(SLEEP)->Stop mode   -> Watchdog     */


#ifndef TEST_SCENARIO
#define TEST_SCENARIO        TEST_NONE
#endif


#define TEST_TRIGGER_LOOP    3U       /* run the scenario in this loop iteration */
#define SW_WDT_LIMIT_MS      2000U
#define LOOP_WORK_MS         1000U


static volatile uint32_t msTicks;     /* free-running, incremented by SysTick   */
static volatile uint32_t loopStart;   /* msTicks value at the start of the loop */

#define LOOP_TIME()       (msTicks - loopStart)


void SysTick_Handler(void)
{
    static uint8_t slot = 0U;

    Log_Tick();
    msTicks++;

    if (++slot > 3U)
        slot = 1U;

    switch (slot) {
        case 1:
            if (LOOP_TIME() > SW_WDT_LIMIT_MS)
                LOG_ERR(ASSERT_ACT_RESET, "SW WDT Reset!");
            break;
        case 2: /* job B */ break;
        case 3: /* job C */ break;
        default: break;
    }
}


static void Delay_ms(uint32_t ms)
{
    uint32_t start = msTicks;
    while ((msTicks - start) < ms);
}


static void Test_Run(void)
{
#if (TEST_SCENARIO != TEST_NONE)
    static uint32_t runs = 0U;

    if (++runs != TEST_TRIGGER_LOOP)
        return;

#if   (TEST_SCENARIO == TEST_SW_WDT)
    LOG_WARN("TEST: main stalls, SW WDT should fire");
    Delay_ms(SW_WDT_LIMIT_MS + 500U);

#elif (TEST_SCENARIO == TEST_IWDG)
    LOG_WARN("TEST: IRQ off + no refresh, IWDG should fire");
    __asm volatile ("cpsid i" : : : "memory");
    Log_Flush();
    for (;;);

#elif (TEST_SCENARIO == TEST_DIV0)
    volatile int a = 10, b = 0, c;
    LOG_WARN("TEST: divide by zero");
    c = a / b;
    (void)c;

#elif (TEST_SCENARIO == TEST_BUSFAULT)
    LOG_WARN("TEST: bus fault");
    (void)*(volatile uint32_t *)0x30000000UL;

#elif (TEST_SCENARIO == TEST_ASSERT_HALT)
    volatile uint32_t ok = 0U;
    LOG_WARN("TEST: assert -> halt");
    DYNAMIC_ASSERT(ok != 0U, "TEST: assert");

#elif (TEST_SCENARIO == TEST_ASSERT_SLEEP)
    LOG_ERR(ASSERT_ACT_SLEEP, "TEST: assert -> sleep");

#endif
#endif /* TEST_SCENARIO != TEST_NONE */
}


int main(void)
{
    Faults_Init();
    Log_Init();                  /* captures the reset cause, keep it first */

    Log_PrintResetCause();
    LOG_INFO("System started");

    WDG_Init();

    for (;;) {
        LOG_INFO("Loop Time %lu ms", (unsigned long)LOOP_TIME());
        loopStart = msTicks;

        Delay_ms(LOOP_WORK_MS);  /* the loop's actual work goes here */
        Test_Run();
        WDG_Refresh();
    }
}
