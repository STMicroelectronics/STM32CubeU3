## <b>TouchSensing_1touchkey_IT Application Description</b>

Use of the TSC to perform continuous acquisitions of one channel in Interrupt mode.

This project is targeted to run on STM32U3A6xx devices on STM32U3A6H-DK board from STMicroelectronics.

At the beginning of the main program the HAL_Init() function is called to reset
all the peripherals, initialize the Flash interface and the systick.
Then the SystemClock_Config() function is used to configure the system
clock (SYSCLK) to run at 96 MHz.

The TSC peripheral configuration is ensured by the HAL_TSC_Init() function.
This later is calling the HAL_TSC_MspInit()function which core is implementing
the configuration of the needed TSC resources according to the used hardware (CLOCK,
GPIO and NVIC). You may update this function to change TSC configuration.

First we initialize the hardware (leds) using BSP.

The TSC acquisition is then initiated by tsl_user_Exec_IT() in interrupt mode.
When the end of acquisition occurs, the acquired data is manipulated using middleware STM32_TouchSensing_Library
and depending on the value under the max threshold values, the corresponding LEDs are set ON.
These threshold values can be modified in Inc/tsl_conf.h, due to disparity linked to board layout quality.

The TSC touchkey resources are mapped as follow:

- TKEY is mapped on PD11 (TSC_GROUP6_IO2).
- TKEY_CS is mapped on PD10 (TSC_GROUP6_IO1).
- SHIELD is mapped on PB12 (TSC_GROUP1_IO1).
- SHIELD_CS is mapped on PB13 (TSC_GROUP1_IO2).

The LEDs are used as follow:

- LED1 toggles when ECS is ON (when no touch is detected (all sensors are in the RELEASE state)).
- LED3 is ON when a touch is detected or touch is sustained.
- LED3 is OFF when the touch is released.
- LED2 toggles when an error occurs.

The TFT LCD is used as follows:

  - The application name is displayed after startup.
  - DETECT is displayed in green while the touchkey is touched.
  - RELEASE is displayed in RED when the touchkey is released.


#### <b>Notes</b>

 1. TSCx instance used and associated resources can be updated in "main.c",
"stm32u3xx_hal_msp.c" and "tsl_user.h" files depending hardware configuration used.

 2. TSLPRM_TKEY_DETECT_IN_TH and TSLPRM_TKEY_DETECT_OUT_TH can be modified in
"tsl_conf.h" if expected result is not satisfied. These threshold values are
linked to the board layout quality.

 3. Care must be taken when using HAL_Delay(), this function provides accurate delay (in milliseconds)
      based on variable incremented in SysTick ISR. This implies that if HAL_Delay() is called from
      a peripheral ISR process, then the SysTick interrupt must have higher priority (numerically lower)
      than the peripheral interrupt. Otherwise the caller ISR process will be blocked.
      To change the SysTick interrupt priority you have to use HAL_NVIC_SetPriority() function.

 4. The application need to ensure that the SysTick time base is always set to 1 millisecond
      to have correct HAL operation.

### <b>Keywords</b>

System, TSC, Input, Output, Alternate function, Toggle, TFT LCD

### <b>Directory contents</b>

  - Inc/stm32u3xx_hal_conf.h          HAL configuration file
  - Inc/stm32u3xx_it.h                Interrupt handlers header file
  - Inc/main.h                         Header for main.c module
  - Inc/stm32u3a6h_discovery_conf.h   STM32U3A6H-DK board configuration file
  - Src/stm32u3xx_it.c                Interrupt handlers
  - Src/main.c                        Main program
  - Src/stm32u3xx_hal_msp.c           HAL MSP file
  - Src/system_stm32u3xx.c            STM32U3xx system source file
  - Src/touchsensing.c                Touch sensing initialization
  - Src/tsl_user.c                    STMTouch user configuration and state machine
  - EWARM/TouchSensing_1touchkey_IT.ewp IAR project file


### <b>Hardware and Software environment</b>

  - This example runs on STM32U3A6xx devices.

  - This example has been tested with STM32U3A6H-DK board and can be
    easily tailored to any other supported device and development board.


### <b>How to use it ?</b>

In order to make the program work, you must do the following :

 - Open your preferred toolchain
 - Rebuild all files and load your image into target memory
 - Run the example

