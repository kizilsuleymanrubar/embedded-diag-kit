#include "../LOG/log.h"

#include <stdarg.h>
#include <stdio.h>

#include "../LOG/log_port.h"


#define LOG_QUEUE_MASK  (LOG_QUEUE_SIZE - 1)


STATIC_ASSERT(LOG_QUEUE_SIZE <= 65536,         "LOG_QUEUE_SIZE must fit the uint16_t indices");
STATIC_ASSERT((LOG_QUEUE_SIZE & LOG_QUEUE_MASK) == 0U, "LOG_QUEUE_SIZE must be a power of 2");
STATIC_ASSERT(LOG_QUEUE_SIZE > LOG_LINE_SIZE,  "queue must be larger than the maximum-size line");

typedef struct {
    uint8_t  data[LOG_QUEUE_SIZE];
    volatile uint16_t head;
    volatile uint16_t tail;
} LogQueue_t;


static LogQueue_t logQueue;


static inline size_t Log_GetFreeSpace(void)
{
    return (size_t)(((unsigned)logQueue.tail - logQueue.head - 1U) & LOG_QUEUE_MASK);
}


static inline void Log_SendNext(void)
{
    LogPort_TxByte(logQueue.data[logQueue.tail]);
    logQueue.tail = (uint16_t)((logQueue.tail + 1U) & LOG_QUEUE_MASK);
}


void Log_Init(void)
{
	LogPort_Init();
	LogReset_Capture();
}


int __attribute__((format(printf, 1, 2))) Log_Print(const char *fmt, ...)
{
	char logLine[LOG_LINE_SIZE];
    va_list ap;
    int n;
    uint32_t state;
    uint16_t head;

    va_start(ap, fmt);
    n = vsnprintf(logLine, LOG_LINE_SIZE - 1, fmt, ap);
    va_end(ap);

    if (n < 0) return -1;
    if (n > LOG_LINE_SIZE - 2)
        n = LOG_LINE_SIZE - 2;

    logLine[n++] = '\r';
    logLine[n++] = '\n';

    state = LogPort_CriticalEnter();

    if ((size_t)n > Log_GetFreeSpace()) {
        LogPort_CriticalExit(state);
        return -1;
    }

    head = logQueue.head;

    for (int i = 0; i < n; ++i) {
        logQueue.data[head] = (uint8_t)logLine[i];
        head = (uint16_t)((head + 1U) & LOG_QUEUE_MASK);
    }

    logQueue.head = head;
    LogPort_CriticalExit(state);

    return n;
}


void Log_Tick(void)
{
    for (int i = 0; i < LOG_TICK_BYTES; ++i) {
        if (logQueue.head == logQueue.tail) return;
        if (!LogPort_IsTxReady()) return;
        Log_SendNext();
    }
}


void Log_Flush(void)
{
    for (unsigned i = 0U; (i < (unsigned)LOG_QUEUE_SIZE) && (logQueue.head != logQueue.tail); ++i) {
        while (!LogPort_IsTxReady());
        Log_SendNext();
    }
}
