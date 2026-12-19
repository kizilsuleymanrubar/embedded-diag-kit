#ifndef LOG_RESET_H_
#define LOG_RESET_H_


typedef enum {
    LOG_RESET_UNKNOWN = 0,
    LOG_RESET_POWER_ON,
    LOG_RESET_BROWN_OUT,
    LOG_RESET_PIN,
    LOG_RESET_SOFTWARE,
    LOG_RESET_WDG,          /* IWDG */
    LOG_RESET_WWDG,         /* WWDG */
    LOG_RESET_LOW_POWER,
} LogResetCause_t;

void            LogReset_Capture(void);     /* called by Log_Init() */
void            Log_PrintResetCause(void);


#endif /* LOG_RESET_H_ */
