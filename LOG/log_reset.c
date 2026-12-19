#include "../LOG/log_reset.h"

#include "../LOG/log.h"
#include "../LOG/log_port.h"


static LogResetCause_t resetCause = LOG_RESET_UNKNOWN;
static uint32_t        resetRaw   = 0U;

static const char *Log_ResetCauseStr(LogResetCause_t cause)
{
    switch (cause) {
        case LOG_RESET_POWER_ON:  return "Power-on";
        case LOG_RESET_BROWN_OUT: return "Brown-out";
        case LOG_RESET_PIN:       return "External pin (NRST)";
        case LOG_RESET_SOFTWARE:  return "Software";
        case LOG_RESET_WDG:       return "Watchdog";
        case LOG_RESET_WWDG:      return "Window watchdog";
        case LOG_RESET_LOW_POWER: return "Low-power";
        default:                  return "Unknown";
    }
}


void LogReset_Capture(void)
{
    resetCause = LogPort_GetResetCause(&resetRaw);
}


void Log_PrintResetCause(void)
{
    const char   *str = Log_ResetCauseStr(resetCause);
    unsigned long raw = (unsigned long)resetRaw;

    switch (resetCause) {
        case LOG_RESET_WDG:
        case LOG_RESET_WWDG:
        case LOG_RESET_BROWN_OUT:
            LOG_WARN("Reset cause: %s (raw 0x%08lX)", str, raw);
            break;
        default:
            LOG_INFO("Reset cause: %s (raw 0x%08lX)", str, raw);
            break;
    }
}
