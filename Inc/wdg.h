#ifndef WDG_H_
#define WDG_H_


#ifndef WDG_TIMEOUT_MS
#define WDG_TIMEOUT_MS   4000U
#endif

_Static_assert((WDG_TIMEOUT_MS >= 100U) && (WDG_TIMEOUT_MS <= 4000U), "WDG_TIMEOUT_MS invalid range");

void WDG_Init(void);
void WDG_Refresh(void);


#endif /* WDG_H_ */
