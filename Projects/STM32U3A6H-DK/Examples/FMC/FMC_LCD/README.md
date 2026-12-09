## <b>FMC_LCD Example Description</b>

This example demonstrates how to drive the ST77916 external TFT LCD (360x390 pixels, RGB565) mounted on the STM32U3A6H-DK board through the FMC asynchronous SRAM memory interface.

The ST77916 LCD controller is accessed via 8-bit FMC NOR/SRAM Bank 2 (chip select on PG9/FMC_NE2). Address line A0 (PF0/FMC_A0) selects between the command register (A0=0) and the data register (A0=1). All pixel writes reach the LCD GRAM through direct FMC memory-mapped byte writes.

**The example acts as follows:**

1. Initializes the HAL, system clock (MSIS at VOS2), GPIO, and instruction cache.
2. Initializes the three board LEDs (GREEN, BLUE, RED).
3. Initializes the ST77916 LCD through `BSP_LCD2_Init()` in landscape orientation (logical size 390 x 360 pixels).
4. Reads back the LCD panel identifier over FMC to confirm the bus is operational.
5. Clears the entire screen to black using `BSP_LCD2_DisplayClear()`.
6. Performs a single-pixel write at (10, 10) as a basic GRAM access self-test.
7. Draws the initial background pattern: four color-filled quadrants covering the full screen:
   - **Top-left** — ST Blue
   - **Top-right** — ST Light Green
   - **Bottom-left** — ST Light Gray
   - **Bottom-right** — ST Dark Blue
8. Overlays a white rectangular frame 8 pixels inside all four edges.
9. Draws yellow center crosshair lines (horizontal at Y = height/2, vertical at X = width/2).
10. Enters the animation loop: every `LCD_DEMO_STEP_DELAY_MS` (1000 ms) it redraws the full background pattern, then draws a 32x32 orange rectangle with red corner pixels that moves diagonally across the inner area.

The FMC SRAM timing is provided by the BSP weak function `MX_FMC_BANK_Init()` in `stm32u3a6h_discovery_lcd.c`. That function can be overridden in application code when custom bus timing values are needed.

STM32U3A6H-DK board LEDs monitor the example status:

- **LED_GREEN** toggles once per animation step (heartbeat, confirms the loop is running).
- **LED_BLUE** lights if the GRAM pixel self-test fails after initialization (FMC bus fault diagnostic).
- **LED_RED** stays on if any BSP init or drawing call returns an error.

#### <b>Notes</b>

1. The example uses the ST77916 BSP component from `Drivers/BSP/Components/st77916` and the STM32U3A6H-DK BSP LCD driver from `Drivers/BSP/stm32u3a6h-dk`.
2. The FMC interface operates in 8-bit asynchronous SRAM mode. The ST77916 `DrawHLine` line buffer is sized for the maximum landscape width (390 pixels = 780 bytes).
3. The board configuration file `Inc/stm32u3a6h_discovery_conf.h` must not override `__HAL_RCC_FMC_CLK_ENABLE()` with a no-op — doing so silently prevents FMC clock gating and causes bus faults on all GRAM write operations.
4. The IAR linker script allocates a 2 KB main stack (`__ICFEDIT_size_cstack__ = 0x800`) to provide headroom for the LCD draw call chain.
5. The `.ioc` file is delivered with `ProjectManager.KeepUserCode=true` so user-code sections survive CubeMX project regeneration.

### <b>Keywords</b>

Display, Graphics, FMC, FSMC, LCD, ST77916, RGB565, SRAM, Memory mapped, External LCD

### <b>Directory contents</b>

        - FMC/FMC_LCD/FMC_LCD.ioc                         STM32CubeMX configuration file
        - FMC/FMC_LCD/Inc/main.h                          Header for main.c module
        - FMC/FMC_LCD/Inc/stm32u3a6h_discovery_conf.h     BSP configuration file
        - FMC/FMC_LCD/Inc/stm32u3xx_hal_conf.h            HAL configuration file
        - FMC/FMC_LCD/Inc/stm32u3xx_it.h                  Interrupt handlers header file
        - FMC/FMC_LCD/Inc/st77916_conf.h                  LCD component configuration file
        - FMC/FMC_LCD/Src/main.c                          Main program
        - FMC/FMC_LCD/Src/stm32u3xx_hal_msp.c             HAL MSP module
        - FMC/FMC_LCD/Src/stm32u3xx_it.c                  Interrupt handlers
        - FMC/FMC_LCD/Src/system_stm32u3xx.c              STM32U3xx system source file

### <b>Hardware and Software environment</b>

- This example runs on STM32U3A6xx devices.
- This example is intended for the STMicroelectronics STM32U3A6H-DK board with ST77916 LCD.

### <b>How to use it ?</b>

#### CubeMX configuration

`FMC_LCD.ioc` targets STM32U3A6ZHT6Q (LQFP144, TrustZone disabled), using
the NUCLEO-U3A6ZH-Q DMA2D IOC device metadata. It requires CubeMX 6.19.0 /
DB.6.0.190 with STM32U3A6 support and STM32Cube FW_U3 V1.5.0RC3.
The toolchain is EWARM V9.20 with the existing 0x800 stack and 0x200 heap.

The configuration selects 48 MHz MSIS/2, SMPS, voltage scale 2, two-way
ICACHE, and FMC bank 2 in 8-bit LCD/SRAM mode. PF0/A0 selects command/data;
PG9/NE2 selects the LCD. Provide the PG9-to-LCD-CS connection used by the BSP
(the BSP describes a fly-wire to the LCD CS on PF12). PF11 is LCD reset,
PF13 is TE input, and PE11 is active-low backlight. FMC address setup/hold
are 10/10, data setup/hold are 10/3, and bus turnaround is 1, matching the BSP.

Generate into a separate working copy before merging. The IOC does not
recreate the ST77916 BSP integration or the drawing/animation code. Retain
the BSP's VddIO2 enable, LCD reset sequence, and explicit display-on call.
Keep only one owner of FMC initialization when merging generated
`MX_FMC_Init()` with the existing BSP-managed FMC path. `KeepUserCode` and
backup settings do not preserve arbitrary edits outside USER CODE sections
or guarantee preservation of the IAR project/linker setup.

The IOC was structurally checked and its FMC parameters checked against an
installed CubeMX peripheral schema. Exact-device CubeMX load/regeneration
and hardware validation remain pending: the installed 6.13/6.17 databases
do not contain STM32U3A6.

In order to make the program work, you must do the following:

- Open your preferred toolchain.
- Rebuild all files and load your image into target memory.
- Run the example.
