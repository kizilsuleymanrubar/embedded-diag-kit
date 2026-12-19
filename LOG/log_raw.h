#ifndef LOG_RAW_H_
#define LOG_RAW_H_

#include <stdint.h>

void Log_RawPuts(const char *s);
void Log_RawPutDec(uint32_t val);
void Log_RawPutHex32(uint32_t val);

#endif /* LOG_RAW_H_ */
