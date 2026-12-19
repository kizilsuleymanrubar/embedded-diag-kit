#ifndef LOG_ASSERT_H_
#define LOG_ASSERT_H_

#include <stdint.h>

#include "../LOG/log_config.h"

#define STATIC_ASSERT(cond, msg)   _Static_assert((cond), msg)

typedef enum {
    ASSERT_ACT_HALT = 0,
    ASSERT_ACT_RESET,
    ASSERT_ACT_SLEEP,
} AssertAction_t;


void Log_Assert(const char *file, uint32_t line, const char *expr,
                const char *reason, AssertAction_t action) __attribute__((noreturn));


#if (LOG_ASSERT_ENABLE == 1U)

#define DYNAMIC_ASSERT(expr, reason)                                     	 					\
    do {                                                                     					\
        if (!(expr)) {                                                       					\
        	Log_Assert(LOG_ASSERT_FILE, (uint32_t)__LINE__, #expr, (reason), ASSERT_ACT_HALT);  \
        }                                                                    					\
    } while (0)

#else
#define DYNAMIC_ASSERT(expr, reason)                                     	 					\
    do {                                                                     					\
        if (0) {                                                             					\
            (void)(expr);                                                    					\
            (void)(reason);                                                 					\
        }                                                                    					\
    } while (0)
#endif


#endif /* LOG_ASSERT_H_ */
