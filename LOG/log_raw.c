#include "../LOG/log_raw.h"

#include "../LOG/log_port.h"



static inline void Raw_PutChar(char c)
{
    while (!LogPort_IsTxReady());
    LogPort_TxByte((uint8_t)c);
}


void Log_RawPuts(const char *s)
{
    if (!s)
        return;

    while (*s) {
        if (*s == '\n')
            Raw_PutChar('\r');
        Raw_PutChar(*s++);
    }
}


void Log_RawPutDec(uint32_t val)
{
    char buf[10];
    int i = 0;

    if (val == 0U) {
        Raw_PutChar('0');
        return;
    }

    while (val > 0U) {
        buf[i++] = (char)('0' + (val % 10U));
        val /= 10U;
    }

    while (i > 0)
        Raw_PutChar(buf[--i]);
}


void Log_RawPutHex32(uint32_t val)
{
    static const char hex[] = "0123456789ABCDEF";

    Log_RawPuts("0x");

    for (int shift = 28; shift >= 0; shift -= 4)
        Raw_PutChar(hex[(val >> shift) & 0x0FU]);
}
