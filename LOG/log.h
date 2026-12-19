#ifndef LOG_H_
#define LOG_H_


#include <stdint.h>

#include "../LOG/log_assert.h"
#include "../LOG/log_config.h"
#include "../LOG/log_reset.h"


STATIC_ASSERT((LOG_LEVEL >= LOG_LEVEL_OFF) && (LOG_LEVEL <= LOG_LEVEL_ALL), "LOG_LEVEL must be 0, 1, 2 or 3");


void Log_Init(void);
int  Log_Print(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
void Log_Tick(void);
void Log_Flush(void);


#if (LOG_LEVEL >= LOG_LEVEL_INFO_ONLY)
#define LOG_INFO(fmt, ...)  Log_Print("[INFO] " fmt, ##__VA_ARGS__)
#else
#define LOG_INFO(fmt, ...)  do { if (0) { (void)Log_Print("[INFO] " fmt, ##__VA_ARGS__); } } while (0)
#endif


#if (LOG_LEVEL >= LOG_LEVEL_INFO_WARN)
#define LOG_WARN(fmt, ...)  Log_Print("[WARN] " fmt, ##__VA_ARGS__)
#else
#define LOG_WARN(fmt, ...)  do { if (0) { (void)Log_Print("[WARN] " fmt, ##__VA_ARGS__); } } while (0)
#endif


#if (LOG_LEVEL >= LOG_LEVEL_ALL)
#define LOG_ERR(action, fmt, ...)                                                       		\
    do {                                                                                		\
        (void)Log_Print("[ERR ] " fmt, ##__VA_ARGS__);                                  		\
        Log_Assert(LOG_ASSERT_FILE, (uint32_t)__LINE__, "LOG_ERR", "Fatal error", (action));    \
    } while (0)
#else
#define LOG_ERR(action, fmt, ...)                                                       		\
    do {                                                                                		\
        if (0) { (void)Log_Print("[ERR ] " fmt, ##__VA_ARGS__); }                       		\
        Log_Assert(LOG_ASSERT_FILE, (uint32_t)__LINE__, "LOG_ERR", "Fatal error", (action));    \
    } while (0)
#endif



#endif /* LOG_H_ */
