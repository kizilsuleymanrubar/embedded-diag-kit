#include "../LOG/log.h"
#include "../LOG/log_port.h"
#include "../LOG/log_raw.h"


static __attribute__((noreturn)) void Execute_Action(AssertAction_t action)
{
    switch (action) {
        case ASSERT_ACT_RESET:
        	LogPort_SystemReset();
        case ASSERT_ACT_SLEEP:
            for (;;)
            	LogPort_SleepMode();
        case ASSERT_ACT_HALT:
        default:
            break;
    }

    while(1);
}


__attribute__((noreturn)) void Log_Assert(const char *file, uint32_t line,
                const char *expr, const char *reason, AssertAction_t action)
{
	(void)LogPort_CriticalEnter();
    Log_Flush();

#if (LOG_ASSERT_ENABLE == 1U)
    Log_RawPuts("\n[ASSERT] ");
    Log_RawPuts(file);
    Log_RawPuts(":");
    Log_RawPutDec(line);
    Log_RawPuts("\n  expr  : ");
    Log_RawPuts(expr);
    Log_RawPuts("\n  reason: ");
    Log_RawPuts(reason);
    Log_RawPuts("\n");

#else

    (void)file;
    (void)line;
    (void)expr;
    (void)reason;
#endif

    Execute_Action(action);
}
