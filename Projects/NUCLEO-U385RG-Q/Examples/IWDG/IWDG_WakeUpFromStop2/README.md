## <b>IWDG_WakeUpFromStop2 Example Description</b>

How to use the IWDG Early Wakeup Interrupt to wake up the STM32U385RGTxQ device
from STOP 2 mode while keeping the application configured for low-power
consumption.

At the beginning of the main program the HAL_Init() function is called to reset
all the peripherals, initialize the Flash interface and the systick. Then the
SystemClock_Config() function is used to configure the system clock (SYSCLK) to
run at 96 MHz.

The IWDG is configured with the LSI clock, prescaler 64, reload value 4095 and
Early Wakeup Interrupt comparator value 64. This configuration is intended for
functional testing. With a nominal 32 kHz LSI clock, the EWI occurs after
approximately 8 seconds:

  EWI time = (4095 - 64) x 64 / 32000 = approximately 8.1 seconds

The watchdog reset timeout is approximately 8.2 seconds if the EWI is not
serviced. The actual timing depends on LSI frequency dispersion. For a longer
low-power test, use prescaler 1024; the EWI then occurs after approximately
129 seconds and the watchdog reset follows shortly after if the EWI is not
serviced.

The IWDG must run while the device is in STOP 2 mode. Before testing this example,
use STM32CubeProgrammer or the debugger option-byte view and set the STM32U385
`IWDG_STOP` option to **run**, not **freeze**. This corresponds to
`FLASH_OPTR_IWDG_STOP` (bit 17). The firmware does not program option bytes.
When this option is set to freeze, the IWDG counter stops in STOP 2 and neither
the Early Wakeup Interrupt nor the wakeup occurs.

The Early Wakeup Interrupt is the STOP 2 wakeup source. The IWDG hardware sets
the EWI flag when the counter reaches the comparator value, and the enabled
`IWDG_IRQn` interrupt exits the `WFI` instruction. The interrupt vector then
calls `IWDG_IRQHandler()`, which calls `HAL_IWDG_IRQHandler()`. The HAL handler
clears the EWI flag and calls `HAL_IWDG_EarlyWakeupCallback()`. The callback
sets the wakeup flag and refreshes the watchdog, so the device wakes from STOP 2
without a watchdog reset.

During each cycle, the example:

 - Refreshes the IWDG counter.
 - Turns LD2 off.
 - Suspends the HAL tick so SysTick cannot wake the device.
 - Enters STOP 2 using `PWR_STOPENTRY_WFI`.

When the IWDG Early Wakeup Interrupt occurs, the callback sets the wakeup flag
and refreshes the IWDG counter. After STOP 2 exit, the application restores the
system clock, resumes the HAL tick, turns LD2 on for 2 seconds, turns it off,
and re-enters STOP 2 mode. If the callback is not reached, the wakeup flag
remains cleared and `Error_Handler()` turns LD2 on permanently.

#### <b>Notes</b>

 1. The IWDG must be allowed to run in Stop mode. Set `IWDG_STOP` to **run** in
   the option bytes; this is independent of the debug setting `DBG_IWDG_STOP`.
  If the option is set to freeze, the example remains in STOP 2 until reset.

 2. Debug support is disabled before entering STOP 2 mode to reduce consumption.
  Re-enable debug only when measuring current is not required.

 3. The wakeup period depends on the LSI frequency dispersion.

 4. The `.ioc` file does not contain the EWI comparator value or the complete
   IWDG interrupt configuration. After regenerating the project, verify that
   `hiwdg.Init.EWI` is set to 64 and that `IWDG_IRQn` is enabled.

 5. The image and board must match. This project targets the STM32U385RGTxQ and
   NUCLEO-U385RG-Q. Do not use it on a NUCLEO-U366RE-Q; use an U366 project with
   the matching startup file, linker file, device configuration and BSP.

### <b>Keywords</b>

System, IWDG, Early Wakeup Interrupt, STOP 2, Low power, Wakeup, LSI

#### <b>Current Consumption(SMPS Enabled(@3.3V))</b>
- Current Consumption (Stop 2) - 4.34 uA
- Current Consumption during RUN Mode - 1779 uA

### <b>Directory contents</b>

  - IWDG/IWDG_WakeUpFromStop2/Inc/stm32u3xx_nucleo_conf.h     BSP configuration file
  - IWDG/IWDG_WakeUpFromStop2/Inc/stm32u3xx_hal_conf.h        HAL configuration file
  - IWDG/IWDG_WakeUpFromStop2/Inc/stm32u3xx_it.h              Interrupt handlers header file
  - IWDG/IWDG_WakeUpFromStop2/Inc/main.h                      Header for main.c module
  - IWDG/IWDG_WakeUpFromStop2/Src/stm32u3xx_it.c              Interrupt handlers
  - IWDG/IWDG_WakeUpFromStop2/Src/main.c                      Main program
  - IWDG/IWDG_WakeUpFromStop2/Src/system_stm32u3xx.c          STM32U3xx system source file

### <b>Hardware and Software environment</b>

  - This example runs on STM32U385RGTxQ devices.

  - This example has been tested with NUCLEO-U385RG-Q board and can be
    easily tailored to any other supported device and development board.

### <b>How to use it ?</b>

In order to make the program work, you must do the following:

 - Open your preferred toolchain.
 - Rebuild all files and load your image into target memory.
 - Run the example.
 - Run the target without an active debug halt. Do not single-step or stop at a
   breakpoint while waiting for the watchdog EWI.
 - With the current prescaler 64 configuration, wait at least 10 seconds. LD2
   must turn on for 2 seconds after the EWI wakeup.
 - For the prescaler 1024 configuration, wait at least 150 seconds for the first
   wakeup.

