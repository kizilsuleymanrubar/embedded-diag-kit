# Embedded Log, Fault and Watchdog Modules

Small C modules for Cortex-M microcontrollers. The Log module prints messages through a queue and also provides asserts and a reset-cause report. The Faults module explains what went wrong after a HardFault. The WDG module wraps the independent watchdog (IWDG).

The reference port is for the STM32F411 and uses only CMSIS, not the HAL. You need GCC or Clang with C11 support.

| Module | Files | Needs |
|---|---|---|
| [Log](#log) | `log.*`, `log_assert.*`, `log_raw.*`, `log_reset.*`, `log_config.h`, `log_port.h`, `log_port_stm32f4xx.c` | - |
| [Faults](#faults) | `faults.c`, `faults.h` | Log, CMSIS |
| [WDG](#wdg) | `wdg.c`, `wdg.h` | CMSIS |

## Log

The Log module prints printf-style messages without waiting for the UART. `Log_Print()` formats each line and puts it in a queue, and `Log_Tick()` sends the queued bytes later, so you must call `Log_Tick()` from a 1 ms tick. If the queue is full, the whole line is dropped and `Log_Print()` returns `-1`. In the STM32 port, `LogPort_Init()` sets up USART2 (PA2, 115200 baud) and SysTick (1 ms, lowest priority) by itself.

```c
void SysTick_Handler(void) { Log_Tick(); }

Log_Init();                       /* starts the UART and the 1 ms SysTick */
Log_PrintResetCause();            /* e.g. "[WARN] Reset cause: Watchdog (raw 0x20000000)" */
LOG_INFO("started, v%d", 1);
LOG_WARN("temp %d C", temp);

DYNAMIC_ASSERT(ptr != NULL, "ptr is null");           /* prints the error, then halts */
LOG_ERR(ASSERT_ACT_RESET, "sensor %d dead", id);      /* logs, sends the queue, then resets */
```

An assert or `LOG_ERR` ends with one of three actions: `ASSERT_ACT_HALT` stops the program, `ASSERT_ACT_RESET` resets the MCU, and `ASSERT_ACT_SLEEP` puts the MCU into a low-power sleep. Before the action, the queue is sent and the assert text is printed: `[ASSERT] file:line`, then the expression and the reason.

The settings are in `log_config.h`. You can also change them with `-D` options in your build.

| Macro | Default | Meaning |
|---|---|---|
| `LOG_LEVEL` | `3` | Which messages are compiled in: 0 = none, 1 = info, 2 = info and warn, 3 = all (including err). |
| `LOG_ASSERT_ENABLE` | `1` | Set to `0` to remove the assert text and `DYNAMIC_ASSERT`. The action of `LOG_ERR` (halt, reset or sleep) still runs. |
| `LOG_LINE_SIZE` | `256` | The longest line, including `\r\n`. Longer lines are cut. |
| `LOG_QUEUE_SIZE` | `1024` | The queue size in bytes. It must be a power of 2, bigger than the line size, and at most 65536. |
| `LOG_TICK_BYTES` | `2` | The most bytes that one `Log_Tick()` call sends. |

To use the module on another MCU, write the functions declared in `log_port.h` (the header has short notes for each one). `LogPort_GetResetCause()` must read the reset flags of your MCU, turn them into a `LogResetCause_t` value, and clear the flags.

## Faults

The Faults module explains a HardFault. It sends out the log queue, prints the fault flags (`HFSR`, `CFSR` and the fault addresses when they are valid) and the saved registers, and then stops. If the [WDG](#wdg) module is running, the MCU resets after the timeout.

```c
Faults_Init();   /* enables the divide-by-zero trap */
```

Example output:

```
HardFault: FORCED
UsageFault: DIVBYZERO
R0  : 0x0000000A
...
PC  : 0x08000A42
xPSR: 0x21000000
```

## WDG

The WDG module starts the independent watchdog (IWDG). The timeout is set with `WDG_TIMEOUT_MS`, from 100 to 4000 milliseconds, with a default of 4000. You must call `WDG_Refresh()` regularly from the main loop. If it is not called in time, the MCU resets.

```c
WDG_Init();

for (;;) {
    /* ... work ... */
    WDG_Refresh();
}
```
