#ifndef LOG_CONFIG_H_
#define LOG_CONFIG_H_


#define LOG_LEVEL_OFF         	0
#define LOG_LEVEL_INFO_ONLY   	1
#define LOG_LEVEL_INFO_WARN   	2
#define LOG_LEVEL_ALL         	3

#ifndef LOG_LEVEL
#define LOG_LEVEL             	LOG_LEVEL_ALL
#endif


#ifndef LOG_ASSERT_ENABLE
#define LOG_ASSERT_ENABLE     	1U
#endif

#if (LOG_ASSERT_ENABLE == 1U)
#define LOG_ASSERT_FILE   		__FILE__
#else
#define LOG_ASSERT_FILE   		((const char *)0)
#endif


#ifndef LOG_LINE_SIZE
#define LOG_LINE_SIZE         	256
#endif

#ifndef LOG_QUEUE_SIZE
#define LOG_QUEUE_SIZE        	1024
#endif

#ifndef LOG_TICK_BYTES
#define LOG_TICK_BYTES        	2
#endif


#endif /* LOG_CONFIG_H_ */
